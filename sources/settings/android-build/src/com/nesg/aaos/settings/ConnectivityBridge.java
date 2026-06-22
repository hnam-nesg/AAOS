package com.nesg.aaos.settings;

import android.Manifest;
import android.annotation.SuppressLint;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothManager;
import android.bluetooth.BluetoothProfile;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.pm.PackageManager;
import android.net.ConnectivityManager;
import android.net.LinkAddress;
import android.net.LinkProperties;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.wifi.ScanResult;
import android.net.wifi.WifiConfiguration;
import android.net.wifi.WifiInfo;
import android.net.wifi.WifiManager;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.text.TextUtils;
import android.util.Log;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

import java.lang.reflect.Method;
import java.net.Inet4Address;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public final class ConnectivityBridge {
    private static final String TAG = "ConnectivityBridge";

    private final Context context;
    private final BluetoothAdapter bluetoothAdapter;
    private final WifiManager wifiManager;
    private final ConnectivityManager connectivityManager;

    private final Map<String, BluetoothDevice> discoveredBluetooth = new LinkedHashMap<>();
    private final Map<String, Integer> bluetoothRssi = new LinkedHashMap<>();
    private final Map<Integer, BluetoothProfile> profileProxies = new HashMap<>();
    private final Set<Integer> pendingBluetoothProfiles = new LinkedHashSet<>();
    private final ArrayDeque<Integer> pendingBluetoothProfileQueue = new ArrayDeque<>();
    private final Handler mainHandler = new Handler(Looper.getMainLooper());
    private String pendingBluetoothConnectAddress = "";
    private String pendingBluetoothBondAddress = "";
    private String deferredBluetoothBondConnectAddress = "";
    private String bluetoothProfileConnectTimeoutAddress = "";
    private boolean bluetoothProfileConnectScheduled;
    private int pendingBluetoothConnectAttempted;
    private int pendingBluetoothConnectAccepted;

    private static final int PROFILE_A2DP_SINK = 11;
    private static final int PROFILE_HEADSET_CLIENT = 16;
    private static final int CONNECTION_POLICY_ALLOWED = 100;
    private static final long POST_BOND_CONNECT_DELAY_MS = 3500L;
    private static final long PROFILE_CONNECT_FIRST_DELAY_MS = 1500L;
    private static final long PROFILE_CONNECT_STEP_DELAY_MS = 2500L;
    private static final long PROFILE_CONNECT_TIMEOUT_MS = 25000L;
    private static final int[] CAR_CLIENT_PROFILES = {
            PROFILE_A2DP_SINK
    };
    private static final int[] ACTIVE_CONNECT_PROFILES = {
            PROFILE_A2DP_SINK
    };

    private final Runnable profileConnectRunnable = () -> {
        synchronized (ConnectivityBridge.this) {
            bluetoothProfileConnectScheduled = false;
            runNextBluetoothProfileConnectLocked();
        }
    };

    private final Runnable postBondConnectRunnable = () -> {
        String address;
        synchronized (ConnectivityBridge.this) {
            address = deferredBluetoothBondConnectAddress;
            deferredBluetoothBondConnectAddress = "";
        }
        if (!TextUtils.isEmpty(address)) {
            Log.i(TAG, "Post-bond auto connect suppressed for stability address="
                    + address);
            lastBluetoothError =
                    "Đã ghép đôi. Nếu điện thoại chưa tự kết nối, chọn thiết bị AAOS trên điện thoại.";
        }
    };

    private final Runnable profileConnectTimeoutRunnable = () -> {
        synchronized (ConnectivityBridge.this) {
            if (!TextUtils.isEmpty(pendingBluetoothConnectAddress)
                    && pendingBluetoothConnectAddress.equals(
                            bluetoothProfileConnectTimeoutAddress)) {
                Log.i(TAG, "Bluetooth profile connect timeout address="
                        + pendingBluetoothConnectAddress
                        + " attempted=" + pendingBluetoothConnectAttempted
                        + " accepted=" + pendingBluetoothConnectAccepted
                        + " pendingProfiles=" + pendingBluetoothProfiles.size());
                finishPendingBluetoothConnectLocked();
            }
        }
    };

    private final BluetoothProfile.ServiceListener profileServiceListener =
            new BluetoothProfile.ServiceListener() {
                @Override
                public void onServiceConnected(
                        int profile, BluetoothProfile proxy) {
                    synchronized (ConnectivityBridge.this) {
                        profileProxies.put(profile, proxy);
                        Log.i(TAG, "Bluetooth profile ready id=" + profile
                                + " proxy=" + proxy.getClass().getSimpleName());
                        if (!TextUtils.isEmpty(pendingBluetoothConnectAddress)
                                && pendingBluetoothProfiles.remove(profile)) {
                            enqueueBluetoothProfileConnectLocked(profile);
                            scheduleBluetoothProfileConnectLocked(
                                    PROFILE_CONNECT_STEP_DELAY_MS);
                        }
                    }
                }

                @Override
                public void onServiceDisconnected(int profile) {
                    synchronized (ConnectivityBridge.this) {
                        profileProxies.remove(profile);
                        Log.i(TAG, "Bluetooth profile disconnected id=" + profile);
                    }
                }
            };

    private boolean wifiScanning;
    private String lastBluetoothError = "";
    private String lastWifiError = "";

    private final BroadcastReceiver receiver = new BroadcastReceiver() {
        @Override
        public void onReceive(Context ignored, Intent intent) {
            if (intent == null || intent.getAction() == null) {
                return;
            }

            final String action = intent.getAction();
            if (BluetoothAdapter.ACTION_STATE_CHANGED.equals(action)) {
                int state = intent.getIntExtra(
                        BluetoothAdapter.EXTRA_STATE, BluetoothAdapter.ERROR);
                Log.i(TAG, "Bluetooth adapter state=" + state);
                synchronized (ConnectivityBridge.this) {
                    if (state == BluetoothAdapter.STATE_OFF
                            || state == BluetoothAdapter.STATE_TURNING_OFF) {
                        cancelPendingBluetoothConnectLocked();
                        cancelPendingBluetoothBondConnectLocked();
                        profileProxies.clear();
                    } else if (state == BluetoothAdapter.STATE_ON) {
                        requestCarProfileProxies();
                    }
                }
            } else if (BluetoothDevice.ACTION_FOUND.equals(action)) {
                BluetoothDevice device = getBluetoothDeviceExtra(intent);
                if (device != null) {
                    Log.i(TAG, "Bluetooth found " + device.getAddress());
                    synchronized (ConnectivityBridge.this) {
                        discoveredBluetooth.put(device.getAddress(), device);
                        bluetoothRssi.put(
                                device.getAddress(),
                                (int) intent.getShortExtra(BluetoothDevice.EXTRA_RSSI, Short.MIN_VALUE));
                    }
                }
            } else if (BluetoothAdapter.ACTION_DISCOVERY_STARTED.equals(action)) {
                lastBluetoothError = "";
                Log.i(TAG, "Bluetooth discovery started");
            } else if (BluetoothAdapter.ACTION_DISCOVERY_FINISHED.equals(action)) {
                Log.i(TAG, "Bluetooth discovery finished, devices="
                        + discoveredBluetooth.size());
            } else if (BluetoothDevice.ACTION_BOND_STATE_CHANGED.equals(action)) {
                BluetoothDevice device = getBluetoothDeviceExtra(intent);
                if (device != null) {
                    int state = device.getBondState();
                    Log.i(TAG, "Bluetooth bond state " + device.getAddress()
                            + " state=" + state);
                    if (state == BluetoothDevice.BOND_BONDED) {
                        synchronized (ConnectivityBridge.this) {
                            if (device.getAddress().equals(pendingBluetoothBondAddress)) {
                                pendingBluetoothBondAddress = "";
                                deferredBluetoothBondConnectAddress = "";
                                mainHandler.removeCallbacks(postBondConnectRunnable);
                                lastBluetoothError =
                                        "Đã ghép đôi. Chờ điện thoại tự hoàn tất kết nối profile.";
                            }
                        }
                    } else if (state == BluetoothDevice.BOND_NONE) {
                        int reason = intent.getIntExtra(
                                "android.bluetooth.device.extra.REASON",
                                Integer.MIN_VALUE);
                        synchronized (ConnectivityBridge.this) {
                            if (device.getAddress().equals(pendingBluetoothBondAddress)) {
                                cancelPendingBluetoothBondConnectLocked();
                            }
                        }
                        if (reason != Integer.MIN_VALUE) {
                            lastBluetoothError = "Ghép đôi thất bại, mã lỗi " + reason;
                        }
                    }
                }
            } else if (BluetoothDevice.ACTION_PAIRING_REQUEST.equals(action)) {
                handlePairingRequest(intent);
            } else if (WifiManager.SCAN_RESULTS_AVAILABLE_ACTION.equals(action)) {
                wifiScanning = false;
                if (!intent.getBooleanExtra(WifiManager.EXTRA_RESULTS_UPDATED, true)) {
                    lastWifiError = "Không thể cập nhật kết quả quét Wi‑Fi";
                }
            } else if (WifiManager.WIFI_STATE_CHANGED_ACTION.equals(action)
                    && wifiManager != null
                    && !wifiManager.isWifiEnabled()) {
                wifiScanning = false;
            }
        }
    };

    @SuppressLint("MissingPermission")
    public ConnectivityBridge(Context sourceContext) {
        context = sourceContext.getApplicationContext();

        BluetoothManager bluetoothManager =
                (BluetoothManager) context.getSystemService(Context.BLUETOOTH_SERVICE);
        bluetoothAdapter = bluetoothManager != null ? bluetoothManager.getAdapter() : null;
        wifiManager = (WifiManager) context.getSystemService(Context.WIFI_SERVICE);
        connectivityManager =
                (ConnectivityManager) context.getSystemService(Context.CONNECTIVITY_SERVICE);

        IntentFilter filter = new IntentFilter();
        filter.addAction(BluetoothAdapter.ACTION_STATE_CHANGED);
        filter.addAction(BluetoothAdapter.ACTION_DISCOVERY_STARTED);
        filter.addAction(BluetoothAdapter.ACTION_DISCOVERY_FINISHED);
        filter.addAction(BluetoothAdapter.ACTION_CONNECTION_STATE_CHANGED);
        filter.addAction(BluetoothDevice.ACTION_FOUND);
        filter.addAction(BluetoothDevice.ACTION_BOND_STATE_CHANGED);
        filter.addAction(BluetoothDevice.ACTION_PAIRING_REQUEST);
        filter.addAction(BluetoothDevice.ACTION_ACL_CONNECTED);
        filter.addAction(BluetoothDevice.ACTION_ACL_DISCONNECTED);
        filter.addAction(WifiManager.WIFI_STATE_CHANGED_ACTION);
        filter.addAction(WifiManager.SCAN_RESULTS_AVAILABLE_ACTION);
        filter.addAction(WifiManager.NETWORK_STATE_CHANGED_ACTION);
        filter.addAction(WifiManager.RSSI_CHANGED_ACTION);

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            context.registerReceiver(receiver, filter, Context.RECEIVER_EXPORTED);
        } else {
            context.registerReceiver(receiver, filter);
        }

        requestCarProfileProxies();
    }

    public synchronized String getBluetoothSnapshot() {
        JSONObject root = new JSONObject();
        JSONArray paired = new JSONArray();
        JSONArray available = new JSONArray();

        try {
            boolean enabled = bluetoothAdapter != null && hasBluetoothConnectPermission()
                    && bluetoothAdapter.isEnabled();
            root.put("ready", bluetoothAdapter != null && hasBluetoothConnectPermission());
            root.put("enabled", enabled);
            root.put("discovering", enabled && bluetoothAdapter.isDiscovering());
            root.put("discoverable",
                    enabled && bluetoothAdapter.getScanMode()
                            == BluetoothAdapter.SCAN_MODE_CONNECTABLE_DISCOVERABLE);

            if (enabled) {
                Set<BluetoothDevice> bonded = bluetoothAdapter.getBondedDevices();
                List<BluetoothDevice> sortedBonded = new ArrayList<>(bonded);
                Collections.sort(sortedBonded, Comparator.comparing(this::safeBluetoothName));
                for (BluetoothDevice device : sortedBonded) {
                    paired.put(bluetoothDeviceJson(device, 0));
                }

                for (BluetoothDevice device : discoveredBluetooth.values()) {
                    if (bonded.contains(device)) {
                        continue;
                    }
                    available.put(bluetoothDeviceJson(
                            device,
                            bluetoothRssi.containsKey(device.getAddress())
                                    ? bluetoothRssi.get(device.getAddress()) : 0));
                }
            }
            root.put("paired", paired);
            root.put("available", available);
            root.put("error", lastBluetoothError);
        } catch (Throwable error) {
            Log.e(TAG, "getBluetoothSnapshot failed", error);
            putSafe(root, "ready", false);
            putSafe(root, "error", errorMessage(error));
        }
        return root.toString();
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean setBluetoothEnabled(boolean enabled) {
        if (bluetoothAdapter == null || !hasBluetoothConnectPermission()) {
            lastBluetoothError = "Bluetooth không khả dụng hoặc thiếu quyền";
            return false;
        }
        try {
            lastBluetoothError = "";
            if (bluetoothAdapter.isEnabled() == enabled) {
                return true;
            }
            if (!enabled) {
                lastBluetoothError =
                        "Tạm khóa thao tác tắt Bluetooth từ Settings để tránh reset Bluetooth HAL";
                Log.w(TAG, "Ignore Bluetooth disable request from Settings");
                return false;
            }
            return bluetoothAdapter.enable();
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "setBluetoothEnabled failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean startBluetoothDiscovery() {
        if (bluetoothAdapter == null || !bluetoothAdapter.isEnabled()) {
            lastBluetoothError = "Bluetooth đang tắt";
            return false;
        }
        if (!hasBluetoothScanPermission()) {
            lastBluetoothError = "Thiếu quyền quét Bluetooth";
            return false;
        }

        try {
            discoveredBluetooth.clear();
            bluetoothRssi.clear();
            if (bluetoothAdapter.isDiscovering()) {
                bluetoothAdapter.cancelDiscovery();
            }
            lastBluetoothError = "";
            boolean started = bluetoothAdapter.startDiscovery();
            if (!started) {
                lastBluetoothError = "Không thể bắt đầu quét Bluetooth";
            } else {
                Log.i(TAG, "startDiscovery accepted");
            }
            return started;
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "startBluetoothDiscovery failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean stopBluetoothDiscovery() {
        if (bluetoothAdapter == null || !hasBluetoothScanPermission()) {
            return false;
        }
        try {
            return !bluetoothAdapter.isDiscovering() || bluetoothAdapter.cancelDiscovery();
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean setBluetoothDiscoverable(boolean discoverable) {
        if (bluetoothAdapter == null || !hasBluetoothConnectPermission()) {
            return false;
        }
        try {
            Method method = BluetoothAdapter.class.getMethod("setScanMode", int.class);
            int mode = discoverable
                    ? BluetoothAdapter.SCAN_MODE_CONNECTABLE_DISCOVERABLE
                    : BluetoothAdapter.SCAN_MODE_CONNECTABLE;
            Object result = method.invoke(bluetoothAdapter, mode);
            return operationResultSucceeded(result);
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.w(TAG, "setBluetoothDiscoverable failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean pairBluetooth(String address) {
        BluetoothDevice device = bluetoothDevice(address);
        if (device == null) {
            return false;
        }
        try {
            stopBluetoothDiscovery();
            cancelPendingBluetoothConnectLocked();
            lastBluetoothError = "";
            if (device.getBondState() == BluetoothDevice.BOND_BONDED) {
                pendingBluetoothBondAddress = "";
                return connectBluetooth(address);
            }
            pendingBluetoothBondAddress = address;
            boolean accepted = device.createBond();
            Log.i(TAG, "createBond " + address + " accepted=" + accepted);
            if (!accepted) {
                pendingBluetoothBondAddress = "";
            }
            return accepted;
        } catch (Throwable error) {
            pendingBluetoothBondAddress = "";
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "pairBluetooth failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean connectBluetooth(String address) {
        BluetoothDevice device = bluetoothDevice(address);
        if (device == null) {
            return false;
        }
        try {
            stopBluetoothDiscovery();
            cancelPendingBluetoothConnectLocked();
            cancelPendingBluetoothBondConnectLocked();
            if (device.getBondState() != BluetoothDevice.BOND_BONDED) {
                return pairBluetooth(address);
            }
            pendingBluetoothConnectAddress = address;
            pendingBluetoothConnectAttempted = 0;
            pendingBluetoothConnectAccepted = 0;
            allowCarProfilePoliciesLocked(device);
            requestCarProfileProxies();
            finishPendingBluetoothConnectLocked();
            lastBluetoothError =
                    "Đã cho phép profile Bluetooth. Nếu chưa kết nối, chọn AAOS trong Bluetooth của điện thoại.";
            Log.i(TAG, "connectBluetooth safe policy-only path address=" + address);
            return true;
        } catch (Throwable error) {
            cancelPendingBluetoothConnectLocked();
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "connectBluetooth failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean disconnectBluetooth(String address) {
        BluetoothDevice device = bluetoothDevice(address);
        if (device == null) {
            return false;
        }
        try {
            cancelPendingBluetoothConnectLocked();
            if (device.getAddress().equals(pendingBluetoothBondAddress)) {
                cancelPendingBluetoothBondConnectLocked();
            }
            int attempted = 0;
            int accepted = 0;
            for (Map.Entry<Integer, BluetoothProfile> entry
                    : profileProxies.entrySet()) {
                if (!isProfileConnectedToDevice(entry.getValue(), device)) {
                    continue;
                }
                attempted++;
                if (invokeProfileOperation(
                        entry.getKey(), entry.getValue(), "disconnect", device)) {
                    accepted++;
                }
            }
            lastBluetoothError = "";
            Log.i(TAG, "disconnectBluetooth " + address
                    + " attempted=" + attempted + " accepted=" + accepted);
            return accepted > 0 || attempted == 0;
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "disconnectBluetooth failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    public synchronized boolean removeBluetoothBond(String address) {
        BluetoothDevice device = bluetoothDevice(address);
        if (device == null) {
            return false;
        }
        try {
            if (device.getAddress().equals(pendingBluetoothConnectAddress)) {
                cancelPendingBluetoothConnectLocked();
            }
            if (device.getAddress().equals(pendingBluetoothBondAddress)) {
                cancelPendingBluetoothBondConnectLocked();
            }
            Method method = BluetoothDevice.class.getMethod("removeBond");
            Object result = method.invoke(device);
            lastBluetoothError = "";
            return !(result instanceof Boolean) || (Boolean) result;
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "removeBluetoothBond failed", error);
            return false;
        }
    }

    public synchronized String getWifiSnapshot() {
        JSONObject root = new JSONObject();
        JSONArray networks = new JSONArray();

        try {
            boolean enabled = wifiManager != null && wifiManager.isWifiEnabled();
            root.put("ready", wifiManager != null);
            root.put("enabled", enabled);
            root.put("scanning", enabled && wifiScanning);
            root.put("error", lastWifiError);

            WifiInfo info = enabled ? wifiManager.getConnectionInfo() : null;
            String currentSsid = info != null ? normalizeSsid(info.getSSID()) : "";
            String currentBssid = info != null ? safeString(info.getBSSID()) : "";
            root.put("connectedSsid", currentSsid);
            root.put("connectedBssid", currentBssid);
            root.put("rssi", info != null ? info.getRssi() : -127);
            root.put("frequency", info != null ? info.getFrequency() : 0);
            root.put("linkSpeed", info != null ? info.getLinkSpeed() : 0);
            root.put("ipAddress", currentIpv4Address());

            Map<String, WifiConfiguration> configured = configuredNetworks();
            Map<String, ScanResult> strongest = new LinkedHashMap<>();
            if (enabled) {
                List<ScanResult> results = wifiManager.getScanResults();
                if (results != null) {
                    for (ScanResult result : results) {
                        if (result == null || TextUtils.isEmpty(result.SSID)) {
                            continue;
                        }
                        String security = wifiSecurity(result.capabilities);
                        String key = result.SSID + "\u0000" + security;
                        ScanResult existing = strongest.get(key);
                        if (existing == null || result.level > existing.level) {
                            strongest.put(key, result);
                        }
                    }
                }
            }

            List<ScanResult> sorted = new ArrayList<>(strongest.values());
            Collections.sort(sorted, (left, right) -> {
                boolean leftConnected = left.SSID.equals(currentSsid);
                boolean rightConnected = right.SSID.equals(currentSsid);
                if (leftConnected != rightConnected) {
                    return leftConnected ? -1 : 1;
                }
                return Integer.compare(right.level, left.level);
            });

            for (ScanResult result : sorted) {
                String security = wifiSecurity(result.capabilities);
                JSONObject item = new JSONObject();
                item.put("ssid", result.SSID);
                item.put("bssid", safeString(result.BSSID));
                item.put("level", result.level);
                item.put("frequency", result.frequency);
                item.put("security", security);
                item.put("secured", !"Mở".equals(security));
                item.put("known", configured.containsKey(result.SSID));
                item.put("connected", result.SSID.equals(currentSsid));
                networks.put(item);
            }
            root.put("networks", networks);
        } catch (Throwable error) {
            Log.e(TAG, "getWifiSnapshot failed", error);
            putSafe(root, "ready", false);
            putSafe(root, "error", errorMessage(error));
        }
        return root.toString();
    }

    public synchronized boolean setWifiEnabled(boolean enabled) {
        if (wifiManager == null) {
            lastWifiError = "Wi‑Fi không khả dụng";
            return false;
        }
        try {
            lastWifiError = "";
            return wifiManager.setWifiEnabled(enabled);
        } catch (Throwable error) {
            lastWifiError = errorMessage(error);
            Log.e(TAG, "setWifiEnabled failed", error);
            return false;
        }
    }

    public synchronized boolean startWifiScan() {
        if (wifiManager == null || !wifiManager.isWifiEnabled()) {
            lastWifiError = "Wi‑Fi đang tắt";
            return false;
        }
        try {
            lastWifiError = "";
            wifiScanning = wifiManager.startScan();
            if (!wifiScanning) {
                lastWifiError = "Yêu cầu quét Wi‑Fi bị từ chối";
            }
            return wifiScanning;
        } catch (Throwable error) {
            wifiScanning = false;
            lastWifiError = errorMessage(error);
            Log.e(TAG, "startWifiScan failed", error);
            return false;
        }
    }

    @SuppressWarnings("deprecation")
    public synchronized boolean connectWifi(String ssid, String password, String security) {
        if (wifiManager == null || TextUtils.isEmpty(ssid)) {
            lastWifiError = "Tên mạng Wi‑Fi không hợp lệ";
            return false;
        }
        if (!wifiManager.isWifiEnabled()) {
            lastWifiError = "Wi‑Fi đang tắt";
            return false;
        }

        try {
            Map<String, WifiConfiguration> configured = configuredNetworks();
            WifiConfiguration existing = configured.get(ssid);
            if (existing != null && TextUtils.isEmpty(password)) {
                boolean enabled = wifiManager.enableNetwork(existing.networkId, true);
                boolean reconnected = wifiManager.reconnect();
                lastWifiError = enabled ? "" : "Không thể bật mạng đã lưu";
                return enabled && reconnected;
            }

            WifiConfiguration config = buildWifiConfiguration(ssid, password, security);
            int networkId = existing == null
                    ? wifiManager.addNetwork(config)
                    : updateExistingNetwork(existing, config);

            if (networkId < 0) {
                lastWifiError = "Không thể lưu cấu hình mạng";
                return false;
            }

            wifiManager.disconnect();
            boolean enabled = wifiManager.enableNetwork(networkId, true);
            boolean reconnected = wifiManager.reconnect();
            lastWifiError = enabled ? "" : "Không thể kích hoạt mạng";
            return enabled && reconnected;
        } catch (Throwable error) {
            lastWifiError = errorMessage(error);
            Log.e(TAG, "connectWifi failed", error);
            return false;
        }
    }

    @SuppressWarnings("deprecation")
    public synchronized boolean disconnectWifi() {
        if (wifiManager == null) {
            return false;
        }
        try {
            lastWifiError = "";
            return wifiManager.disconnect();
        } catch (Throwable error) {
            lastWifiError = errorMessage(error);
            return false;
        }
    }

    @SuppressWarnings("deprecation")
    public synchronized boolean forgetWifi(String ssid) {
        if (wifiManager == null || TextUtils.isEmpty(ssid)) {
            return false;
        }
        try {
            boolean removed = false;
            for (WifiConfiguration config : configuredNetworks().values()) {
                if (ssid.equals(normalizeSsid(config.SSID))) {
                    removed |= wifiManager.removeNetwork(config.networkId);
                }
            }
            if (removed) {
                wifiManager.saveConfiguration();
                lastWifiError = "";
            } else {
                lastWifiError = "Không tìm thấy mạng đã lưu";
            }
            return removed;
        } catch (Throwable error) {
            lastWifiError = errorMessage(error);
            Log.e(TAG, "forgetWifi failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    private JSONObject bluetoothDeviceJson(BluetoothDevice device, int rssi) throws JSONException {
        JSONObject item = new JSONObject();
        item.put("id", device.getAddress());
        item.put("name", safeBluetoothName(device));
        item.put("address", device.getAddress());
        item.put("paired", device.getBondState() == BluetoothDevice.BOND_BONDED);
        item.put("connected", isBluetoothConnected(device));
        item.put("rssi", rssi);
        return item;
    }

    @SuppressLint("MissingPermission")
    private String safeBluetoothName(BluetoothDevice device) {
        try {
            String alias = device.getAlias();
            if (!TextUtils.isEmpty(alias)) {
                return alias;
            }
            String name = device.getName();
            return TextUtils.isEmpty(name) ? device.getAddress() : name;
        } catch (Throwable ignored) {
            return device.getAddress();
        }
    }

    private boolean isBluetoothConnected(BluetoothDevice device) {
        try {
            Method method = BluetoothDevice.class.getMethod("isConnected");
            Object result = method.invoke(device);
            return result instanceof Boolean && (Boolean) result;
        } catch (Throwable ignored) {
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    private void requestCarProfileProxies() {
        if (bluetoothAdapter == null
                || !hasBluetoothConnectPermission()
                || !bluetoothAdapter.isEnabled()) {
            return;
        }
        for (int profile : CAR_CLIENT_PROFILES) {
            if (profileProxies.containsKey(profile)) {
                continue;
            }
            try {
                boolean requested = bluetoothAdapter.getProfileProxy(
                        context, profileServiceListener, profile);
                Log.i(TAG, "Request Bluetooth profile id=" + profile
                        + " accepted=" + requested);
            } catch (Throwable error) {
                Log.w(TAG, "Unable to request Bluetooth profile id=" + profile, error);
            }
        }
    }

    private boolean connectProfile(
            int profile, BluetoothProfile proxy, BluetoothDevice device) {
        setProfileConnectionPolicy(profile, proxy, device);
        return invokeProfileOperation(profile, proxy, "connect", device);
    }

    private void allowCarProfilePoliciesLocked(BluetoothDevice device) {
        for (int profile : CAR_CLIENT_PROFILES) {
            BluetoothProfile proxy = profileProxies.get(profile);
            if (proxy == null) {
                continue;
            }
            setProfileConnectionPolicy(profile, proxy, device);
        }
    }

    private void enqueueBluetoothProfileConnectLocked(int profile) {
        if (!pendingBluetoothProfileQueue.contains(profile)) {
            pendingBluetoothProfileQueue.addLast(profile);
        }
    }

    private void scheduleBluetoothProfileConnectLocked(long delayMs) {
        if (bluetoothProfileConnectScheduled
                || TextUtils.isEmpty(pendingBluetoothConnectAddress)
                || pendingBluetoothProfileQueue.isEmpty()) {
            return;
        }
        bluetoothProfileConnectScheduled = true;
        mainHandler.postDelayed(profileConnectRunnable, delayMs);
    }

    @SuppressLint("MissingPermission")
    private void runNextBluetoothProfileConnectLocked() {
        if (TextUtils.isEmpty(pendingBluetoothConnectAddress)
                || bluetoothAdapter == null
                || !bluetoothAdapter.isEnabled()) {
            cancelPendingBluetoothConnectLocked();
            return;
        }

        BluetoothDevice device = bluetoothDevice(pendingBluetoothConnectAddress);
        if (device == null) {
            cancelPendingBluetoothConnectLocked();
            return;
        }
        if (device.getBondState() != BluetoothDevice.BOND_BONDED) {
            lastBluetoothError = "Thiết bị chưa ghép đôi";
            cancelPendingBluetoothConnectLocked();
            return;
        }

        while (!pendingBluetoothProfileQueue.isEmpty()) {
            int profile = pendingBluetoothProfileQueue.removeFirst();
            BluetoothProfile proxy = profileProxies.get(profile);
            if (proxy == null) {
                pendingBluetoothProfiles.add(profile);
                continue;
            }

            pendingBluetoothConnectAttempted++;
            boolean accepted = isProfileConnectedToDevice(proxy, device)
                    || connectProfile(profile, proxy, device);
            if (accepted) {
                pendingBluetoothConnectAccepted++;
            }
            Log.i(TAG, "Bluetooth queued connect step address="
                    + device.getAddress()
                    + " profile=" + profile
                    + " attempted=" + pendingBluetoothConnectAttempted
                    + " accepted=" + pendingBluetoothConnectAccepted
                    + " remaining=" + pendingBluetoothProfileQueue.size());
            break;
        }

        if (!pendingBluetoothProfileQueue.isEmpty()) {
            scheduleBluetoothProfileConnectLocked(PROFILE_CONNECT_STEP_DELAY_MS);
            return;
        }

        if (pendingBluetoothProfiles.isEmpty()) {
            if (pendingBluetoothConnectAttempted > 0
                    && pendingBluetoothConnectAccepted == 0) {
                lastBluetoothError =
                        "Thiết bị từ chối kết nối profile Bluetooth";
            }
            finishPendingBluetoothConnectLocked();
        } else {
            requestCarProfileProxies();
        }
    }

    private void startBluetoothProfileConnectTimeoutLocked(String address) {
        bluetoothProfileConnectTimeoutAddress = address;
        mainHandler.removeCallbacks(profileConnectTimeoutRunnable);
        mainHandler.postDelayed(
                profileConnectTimeoutRunnable, PROFILE_CONNECT_TIMEOUT_MS);
    }

    private void finishPendingBluetoothConnectLocked() {
        pendingBluetoothConnectAddress = "";
        pendingBluetoothProfiles.clear();
        pendingBluetoothProfileQueue.clear();
        bluetoothProfileConnectTimeoutAddress = "";
        bluetoothProfileConnectScheduled = false;
        mainHandler.removeCallbacks(profileConnectRunnable);
        mainHandler.removeCallbacks(profileConnectTimeoutRunnable);
    }

    private void cancelPendingBluetoothConnectLocked() {
        finishPendingBluetoothConnectLocked();
        pendingBluetoothConnectAttempted = 0;
        pendingBluetoothConnectAccepted = 0;
    }

    private void cancelPendingBluetoothBondConnectLocked() {
        pendingBluetoothBondAddress = "";
        deferredBluetoothBondConnectAddress = "";
        mainHandler.removeCallbacks(postBondConnectRunnable);
    }

    private void disconnectConnectedDevicesExceptLocked(BluetoothDevice target) {
        for (Map.Entry<Integer, BluetoothProfile> entry : profileProxies.entrySet()) {
            for (BluetoothDevice connected : connectedProfileDevices(entry.getValue())) {
                if (sameBluetoothDevice(connected, target)) {
                    continue;
                }
                invokeProfileOperation(
                        entry.getKey(), entry.getValue(), "disconnect", connected);
            }
        }
    }

    private List<BluetoothDevice> connectedProfileDevices(BluetoothProfile proxy) {
        try {
            List<BluetoothDevice> devices = proxy.getConnectedDevices();
            return devices != null ? devices : Collections.emptyList();
        } catch (Throwable error) {
            Log.w(TAG, "Unable to query connected Bluetooth profile devices", error);
            return Collections.emptyList();
        }
    }

    private boolean isProfileConnectedToDevice(
            BluetoothProfile proxy, BluetoothDevice device) {
        for (BluetoothDevice connected : connectedProfileDevices(proxy)) {
            if (sameBluetoothDevice(connected, device)) {
                return true;
            }
        }
        return false;
    }

    private boolean sameBluetoothDevice(BluetoothDevice left, BluetoothDevice right) {
        return left != null
                && right != null
                && left.getAddress() != null
                && left.getAddress().equals(right.getAddress());
    }

    private void setProfileConnectionPolicy(
            int profile, BluetoothProfile proxy, BluetoothDevice device) {
        try {
            Method policyMethod = proxy.getClass().getMethod(
                    "setConnectionPolicy", BluetoothDevice.class, int.class);
            Object result = policyMethod.invoke(
                    proxy, device, CONNECTION_POLICY_ALLOWED);
            Log.i(TAG, "Bluetooth profile " + profile
                    + " policy ALLOWED result=" + result);
        } catch (NoSuchMethodException ignored) {
            // Older profile proxies may not expose policy control.
        } catch (Throwable error) {
            Log.w(TAG, "Unable to set Bluetooth profile policy id=" + profile, error);
        }
    }

    private boolean invokeProfileOperation(
            int profile,
            BluetoothProfile proxy,
            String operation,
            BluetoothDevice device) {
        try {
            Method method = proxy.getClass().getMethod(
                    operation, BluetoothDevice.class);
            Object result = method.invoke(proxy, device);
            boolean accepted = operationResultSucceeded(result);
            Log.i(TAG, "Bluetooth profile " + profile + " " + operation
                    + " result=" + result + " accepted=" + accepted);
            return accepted;
        } catch (NoSuchMethodException error) {
            Log.i(TAG, "Bluetooth profile " + profile
                    + " has no " + operation + " API");
            return false;
        } catch (Throwable error) {
            Log.w(TAG, "Bluetooth profile " + profile
                    + " " + operation + " failed", error);
            return false;
        }
    }

    @SuppressLint("MissingPermission")
    private BluetoothDevice bluetoothDevice(String address) {
        if (bluetoothAdapter == null || TextUtils.isEmpty(address)
                || !BluetoothAdapter.checkBluetoothAddress(address)) {
            lastBluetoothError = "Địa chỉ thiết bị Bluetooth không hợp lệ";
            return null;
        }
        try {
            return bluetoothAdapter.getRemoteDevice(address);
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            return null;
        }
    }

    private BluetoothDevice getBluetoothDeviceExtra(Intent intent) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            return intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE, BluetoothDevice.class);
        }
        return intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
    }

    @SuppressLint("MissingPermission")
    private void handlePairingRequest(Intent intent) {
        BluetoothDevice device = getBluetoothDeviceExtra(intent);
        if (device == null) {
            return;
        }

        int variant = intent.getIntExtra(
                BluetoothDevice.EXTRA_PAIRING_VARIANT,
                Integer.MIN_VALUE);
        int key = intent.getIntExtra(
                BluetoothDevice.EXTRA_PAIRING_KEY,
                Integer.MIN_VALUE);
        Log.i(TAG, "Bluetooth pairing request " + device.getAddress()
                + " variant=" + variant + " key=" + key);

        try {
            if (variant == 2 || variant == 3 || variant == 6) {
                device.setPairingConfirmation(true);
                lastBluetoothError = key >= 0
                        ? String.format(
                                "Xác nhận mã %06d trên điện thoại", key)
                        : "Xác nhận yêu cầu ghép đôi trên điện thoại";
            } else if (variant == 4 || variant == 5) {
                lastBluetoothError = key >= 0
                        ? String.format(
                                "Nhập mã %06d trên điện thoại", key)
                        : "Kiểm tra mã ghép đôi trên điện thoại";
            } else {
                lastBluetoothError =
                        "Hoàn tất yêu cầu ghép đôi trên điện thoại";
            }
        } catch (Throwable error) {
            lastBluetoothError = errorMessage(error);
            Log.e(TAG, "Unable to handle Bluetooth pairing request", error);
        }
    }

    private boolean hasBluetoothConnectPermission() {
        return Build.VERSION.SDK_INT < Build.VERSION_CODES.S
                || context.checkSelfPermission(Manifest.permission.BLUETOOTH_CONNECT)
                        == PackageManager.PERMISSION_GRANTED;
    }

    private boolean hasBluetoothScanPermission() {
        return Build.VERSION.SDK_INT < Build.VERSION_CODES.S
                || context.checkSelfPermission(Manifest.permission.BLUETOOTH_SCAN)
                        == PackageManager.PERMISSION_GRANTED;
    }

    private Map<String, WifiConfiguration> configuredNetworks() {
        Map<String, WifiConfiguration> result = new LinkedHashMap<>();
        if (wifiManager == null) {
            return result;
        }
        List<WifiConfiguration> configurations = wifiManager.getConfiguredNetworks();
        if (configurations == null) {
            return result;
        }
        for (WifiConfiguration config : configurations) {
            String ssid = normalizeSsid(config.SSID);
            if (!TextUtils.isEmpty(ssid)) {
                result.put(ssid, config);
            }
        }
        return result;
    }

    @SuppressWarnings("deprecation")
    private WifiConfiguration buildWifiConfiguration(
            String ssid, String password, String security) {
        WifiConfiguration config = new WifiConfiguration();
        config.SSID = quote(ssid);

        String normalizedSecurity = security == null ? "" : security.toUpperCase();
        if (normalizedSecurity.contains("WEP")) {
            config.wepKeys[0] = quote(password);
            config.wepTxKeyIndex = 0;
            config.allowedKeyManagement.set(WifiConfiguration.KeyMgmt.NONE);
            config.allowedAuthAlgorithms.set(WifiConfiguration.AuthAlgorithm.OPEN);
            config.allowedAuthAlgorithms.set(WifiConfiguration.AuthAlgorithm.SHARED);
        } else if (normalizedSecurity.contains("WPA")
                || normalizedSecurity.contains("SAE")
                || normalizedSecurity.contains("PSK")) {
            config.preSharedKey = quote(password);
            config.allowedKeyManagement.set(WifiConfiguration.KeyMgmt.WPA_PSK);
        } else {
            config.allowedKeyManagement.set(WifiConfiguration.KeyMgmt.NONE);
        }
        return config;
    }

    @SuppressWarnings("deprecation")
    private int updateExistingNetwork(
            WifiConfiguration existing, WifiConfiguration replacement) {
        replacement.networkId = existing.networkId;
        int updated = wifiManager.updateNetwork(replacement);
        return updated >= 0 ? updated : existing.networkId;
    }

    private String currentIpv4Address() {
        if (connectivityManager == null) {
            return "";
        }
        for (Network network : connectivityManager.getAllNetworks()) {
            NetworkCapabilities capabilities =
                    connectivityManager.getNetworkCapabilities(network);
            if (capabilities == null
                    || !capabilities.hasTransport(NetworkCapabilities.TRANSPORT_WIFI)) {
                continue;
            }
            LinkProperties properties = connectivityManager.getLinkProperties(network);
            if (properties == null) {
                continue;
            }
            for (LinkAddress address : properties.getLinkAddresses()) {
                if (address.getAddress() instanceof Inet4Address) {
                    return address.getAddress().getHostAddress();
                }
            }
        }
        return "";
    }

    private static String wifiSecurity(String capabilities) {
        String value = capabilities == null ? "" : capabilities.toUpperCase();
        if (value.contains("WPA3") || value.contains("SAE")) {
            return "WPA3";
        }
        if (value.contains("WPA2")) {
            return "WPA2";
        }
        if (value.contains("WPA")) {
            return "WPA";
        }
        if (value.contains("WEP")) {
            return "WEP";
        }
        if (value.contains("EAP")) {
            return "Enterprise";
        }
        if (value.contains("OWE")) {
            return "OWE";
        }
        return "Mở";
    }

    private static boolean operationResultSucceeded(Object result) {
        if (result instanceof Boolean) {
            return (Boolean) result;
        }
        if (result instanceof Integer) {
            return (Integer) result == 0;
        }
        return result != null;
    }

    private static String normalizeSsid(String ssid) {
        if (ssid == null || WifiManager.UNKNOWN_SSID.equals(ssid)) {
            return "";
        }
        if (ssid.length() >= 2 && ssid.startsWith("\"") && ssid.endsWith("\"")) {
            return ssid.substring(1, ssid.length() - 1);
        }
        return ssid;
    }

    private static String quote(String value) {
        String escaped = value == null ? "" : value.replace("\\", "\\\\").replace("\"", "\\\"");
        return "\"" + escaped + "\"";
    }

    private static String safeString(String value) {
        return value == null ? "" : value;
    }

    private static String errorMessage(Throwable error) {
        Throwable cause = error.getCause() != null ? error.getCause() : error;
        String message = cause.getMessage();
        return TextUtils.isEmpty(message) ? cause.getClass().getSimpleName() : message;
    }

    private static void putSafe(JSONObject object, String key, Object value) {
        try {
            object.put(key, value);
        } catch (JSONException ignored) {
        }
    }
}
