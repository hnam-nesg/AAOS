package com.nesg.aaos.launcher;

import android.app.Service;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.os.Build;
import android.os.Handler;
import android.os.IBinder;
import android.os.Looper;
import android.provider.Settings;
import android.util.Log;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.TextView;

import com.nesg.aaos.overlay.SystemOverlaySlideAnimator;

import org.qtproject.qt.android.QtQmlStatus;
import org.qtproject.qt.android.QtQmlStatusChangeListener;
import org.qtproject.qt.android.QtQuickView;
import org.qtproject.qt.android.QtQuickViewContent;

public class LauncherOverlayService extends Service {
    private static final String TAG = "LauncherOverlayService";

    public static final String ACTION_SHOW = "com.nesg.aaos.launcher.action.SHOW";
    public static final String ACTION_HIDE = "com.nesg.aaos.launcher.action.HIDE";

    private static final String HOME_PACKAGE = "com.nesg.aaos.homescreen";
    private static final String[] MANAGED_OVERLAY_PACKAGES = {
            "com.nesg.aaos.drivemode",
            "com.nesg.aaos.hvac",
            "com.nesg.aaos.launcher",
            "com.nesg.aaos.light",
            "com.nesg.aaos.mediaplayer",
            "com.nesg.aaos.mirror",
            "com.openautolink.app",
            "com.nesg.aaos.settings",
            "com.nesg.aaos.steering"
    };

    private static final int PANEL_WIDTH = 1200;
    private static final int PANEL_HEIGHT = 660;
    private static final int PANEL_X = 80;
    private static final int PANEL_Y = 55;
    private static final float SLIDE_DISTANCE = PANEL_HEIGHT + 100.0f;

    private static final String QML_URI = "qrc:/Launcher.qml";
    private static final String QT_APP_LIB_NAME = "launcher_standalone";

    private WindowManager windowManager;
    private Handler mainHandler;
    private WindowManager.LayoutParams overlayParams;
    private FrameLayout overlayRoot;
    private QtQuickView qtQuickView;
    private TextView debugText;
    private boolean overlayAttached = false;
    private long activationSerial = 0;

    private static LauncherOverlayService instance;

    @Override
    public void onCreate() {
        super.onCreate();
        instance = this;
        mainHandler = new Handler(Looper.getMainLooper());
        windowManager = (WindowManager) getSystemService(Context.WINDOW_SERVICE);
        Log.i(TAG, "onCreate");
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        String action = intent != null ? intent.getAction() : null;
        Log.i(TAG, "onStartCommand action=" + action);

        if (ACTION_HIDE.equals(action)) {
            activationSerial++;
            setOverlayActive(false);
            return START_NOT_STICKY;
        }

        if (!ACTION_SHOW.equals(action)) {
            return START_NOT_STICKY;
        }

        requestOverlayActivation();
        return START_NOT_STICKY;
    }

    private void requestOverlayActivation() {
        bringHomescreenToFront();
        final long requestId = ++activationSerial;
        hideNextManagedOverlay(requestId, 0);
    }

    private void hideNextManagedOverlay(final long requestId, int index) {
        if (requestId != activationSerial) {
            return;
        }

        int nextIndex = index;
        while (nextIndex < MANAGED_OVERLAY_PACKAGES.length
                && getPackageName().equals(MANAGED_OVERLAY_PACKAGES[nextIndex])) {
            nextIndex++;
        }

        if (nextIndex >= MANAGED_OVERLAY_PACKAGES.length) {
            showOverlay();
            return;
        }

        final int followingIndex = nextIndex + 1;
        final String targetPackage = MANAGED_OVERLAY_PACKAGES[nextIndex];
        Intent activationIntent = createActivationIntent(targetPackage, getPackageName());

        try {
            sendOrderedBroadcast(
                    activationIntent,
                    null,
                    new BroadcastReceiver() {
                        @Override
                        public void onReceive(Context context, Intent intent) {
                            hideNextManagedOverlay(requestId, followingIndex);
                        }
                    },
                    null,
                    0,
                    null,
                    null);
        } catch (Throwable t) {
            Log.w(TAG, "Unable to deactivate " + targetPackage, t);
            hideNextManagedOverlay(requestId, followingIndex);
        }
    }

    private Intent createActivationIntent(String targetPackage, String activePackage) {
        Intent intent = new Intent(OverlayActivationReceiver.ACTION_ACTIVATE);
        intent.setPackage(targetPackage);
        intent.putExtra(OverlayActivationReceiver.EXTRA_ACTIVE_PACKAGE, activePackage);
        intent.addFlags(Intent.FLAG_RECEIVER_FOREGROUND);
        return intent;
    }

    private void showOverlay() {
        if (overlayRoot != null && overlayAttached) {
            setOverlayActive(true);
            Log.i(TAG, "Existing launcher overlay activated");
            return;
        }

        if (!canShowOverlay()) {
            return;
        }

        try {
            createOverlayView();
            overlayParams = createOverlayParams();
            SystemOverlaySlideAnimator.prepareForAttach(
                    overlayRoot, overlayParams, SLIDE_DISTANCE);
            windowManager.addView(overlayRoot, overlayParams);
            overlayAttached = true;
            overlayRoot.post(() -> setOverlayActive(true));
            Log.i(TAG, "Launcher overlay added");
        } catch (Throwable t) {
            Log.e(TAG, "Unable to show launcher overlay", t);
            hideOverlay();
        }
    }

    private boolean canShowOverlay() {
        return windowManager != null
                && (Build.VERSION.SDK_INT < Build.VERSION_CODES.M
                    || Settings.canDrawOverlays(this));
    }

    private void createOverlayView() {
        overlayRoot = new FrameLayout(this);
        overlayRoot.setClipChildren(true);
        overlayRoot.setClipToPadding(true);
        overlayRoot.setBackgroundColor(Color.TRANSPARENT);

        debugText = new TextView(this);
        debugText.setText("LOADING Launcher.qml...");
        debugText.setTextColor(Color.WHITE);
        debugText.setTextSize(18);
        debugText.setGravity(Gravity.CENTER);
        debugText.setBackgroundColor(Color.argb(120, 0, 0, 0));
        debugText.setVisibility(View.GONE);

        qtQuickView = new QtQuickView(this, QML_URI, QT_APP_LIB_NAME);
        qtQuickView.setBackgroundColor(Color.TRANSPARENT);
        qtQuickView.connectSignalListener(
                "appRequested",
                String.class,
                (signalName, appId) ->
                        mainHandler.post(() -> handleApplicationRequest(appId)));

        qtQuickView.setStatusChangeListener(new QtQmlStatusChangeListener() {
            @Override
            public void onStatusChanged(QtQmlStatus status, QtQuickViewContent content) {
                Log.i(TAG, "QtQuickView status=" + status);
                mainHandler.post(() -> {
                    if (debugText == null) {
                        return;
                    }
                    if (status == QtQmlStatus.READY) {
                        debugText.setVisibility(View.GONE);
                    } else if (status == QtQmlStatus.ERROR) {
                        debugText.setText("Launcher.qml LOAD ERROR");
                        debugText.setVisibility(View.VISIBLE);
                        debugText.bringToFront();
                    }
                });
            }
        });

        overlayRoot.addView(
                qtQuickView,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT));
        overlayRoot.addView(
                debugText,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT));
    }

    private void handleApplicationRequest(String appId) {
        if (appId == null || appId.isEmpty()) {
            return;
        }

        if ("homescreen".equals(appId)) {
            returnToHomescreen();
            return;
        }

        String packageName = packageForAppId(appId);
        if (packageName == null) {
            Log.w(TAG, "Unknown appId=" + appId);
            return;
        }

        PackageManager packageManager = getPackageManager();
        Intent launchIntent = packageManager.getLaunchIntentForPackage(packageName);
        if (launchIntent == null) {
            Log.w(TAG, "No launch activity for " + packageName);
            return;
        }

        setOverlayActive(false);
        launchIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        try {
            startActivity(launchIntent);
        } catch (Throwable t) {
            Log.e(TAG, "Unable to launch " + packageName, t);
            setOverlayActive(true);
        }
    }

    private String packageForAppId(String appId) {
        switch (appId) {
            case "mediaplayer":
                return "com.nesg.aaos.mediaplayer";
            case "navigation":
                return "com.nesg.aaos.navigation";
            case "social":
                return "com.nesg.aaos.social";
            case "settings":
                return "com.nesg.aaos.settings";
            case "phone":
                return "com.nesg.aaos.phone";
            case "drivemode":
                return "com.nesg.aaos.drivemode";
            case "hvac":
                return "com.nesg.aaos.hvac";
            case "light":
                return "com.nesg.aaos.light";
            case "mirror":
                return "com.nesg.aaos.mirror";
            case "steering":
                return "com.nesg.aaos.steering";
            case "androidauto":
                return "com.openautolink.app";
            default:
                return null;
        }
    }

    private void returnToHomescreen() {
        activationSerial++;
        setOverlayActive(false);

        for (String targetPackage : MANAGED_OVERLAY_PACKAGES) {
            if (!getPackageName().equals(targetPackage)) {
                sendBroadcast(createActivationIntent(targetPackage, HOME_PACKAGE));
            }
        }

        bringHomescreenToFront();
    }

    private boolean bringHomescreenToFront() {
        Intent homeIntent = getPackageManager().getLaunchIntentForPackage(HOME_PACKAGE);
        if (homeIntent == null) {
            Log.e(TAG, "No launch activity for " + HOME_PACKAGE);
            return false;
        }

        homeIntent.addFlags(
                Intent.FLAG_ACTIVITY_NEW_TASK
                        | Intent.FLAG_ACTIVITY_CLEAR_TOP
                        | Intent.FLAG_ACTIVITY_SINGLE_TOP
                        | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);

        try {
            startActivity(homeIntent);
            Log.i(TAG, "Homescreen moved to foreground");
            return true;
        } catch (Throwable t) {
            Log.e(TAG, "Unable to move Homescreen to foreground", t);
            return false;
        }
    }

    private WindowManager.LayoutParams createOverlayParams() {
        WindowManager.LayoutParams params = new WindowManager.LayoutParams(
                PANEL_WIDTH,
                PANEL_HEIGHT,
                WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE
                        | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                        | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS
                        | WindowManager.LayoutParams.FLAG_HARDWARE_ACCELERATED,
                PixelFormat.TRANSLUCENT);

        params.gravity = Gravity.TOP | Gravity.START;
        params.x = PANEL_X;
        params.y = PANEL_Y;
        params.setFitInsetsTypes(0);
        params.layoutInDisplayCutoutMode =
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
        params.setTitle("NESG Launcher Overlay");
        return params;
    }

    private void setOverlayActive(boolean active) {
        if (windowManager == null || overlayRoot == null || overlayParams == null
                || !overlayAttached) {
            return;
        }

        if (active) {
            SystemOverlaySlideAnimator.show(
                    TAG, windowManager, overlayRoot, overlayParams, SLIDE_DISTANCE);
        } else {
            SystemOverlaySlideAnimator.hide(
                    TAG, windowManager, overlayRoot, overlayParams, SLIDE_DISTANCE);
        }
    }

    static void deactivateForAnotherOverlay(String activePackage) {
        LauncherOverlayService service = instance;
        if (service == null || service.getPackageName().equals(activePackage)) {
            return;
        }

        service.activationSerial++;
        service.setOverlayActive(false);
        Log.i(TAG, "Deactivated for " + activePackage);
    }

    private void hideOverlay() {
        if (windowManager != null && overlayRoot != null && overlayAttached) {
            try {
                windowManager.removeViewImmediate(overlayRoot);
            } catch (Throwable t) {
                Log.e(TAG, "Unable to remove launcher overlay", t);
            }
        }

        overlayAttached = false;
        overlayParams = null;
        qtQuickView = null;
        debugText = null;
        overlayRoot = null;
    }

    @Override
    public void onDestroy() {
        activationSerial++;
        if (instance == this) {
            instance = null;
        }
        hideOverlay();
        super.onDestroy();
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }
}
