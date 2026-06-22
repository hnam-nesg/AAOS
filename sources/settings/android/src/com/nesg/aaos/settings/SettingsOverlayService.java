package com.nesg.aaos.settings;

import android.app.Service;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.os.Build;
import android.os.IBinder;
import android.provider.Settings;
import android.util.Log;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.view.inputmethod.InputMethodManager;
import android.widget.FrameLayout;
import android.widget.TextView;

import com.nesg.aaos.overlay.SystemOverlaySlideAnimator;

import org.qtproject.qt.android.QtQmlStatus;
import org.qtproject.qt.android.QtQmlStatusChangeListener;
import org.qtproject.qt.android.QtQuickView;
import org.qtproject.qt.android.QtQuickViewContent;

public class SettingsOverlayService extends Service {
    private static final String TAG = "SettingsOverlayService";

    public static final String ACTION_SHOW = "com.nesg.aaos.settings.action.SHOW";
    public static final String ACTION_HIDE = "com.nesg.aaos.settings.action.HIDE";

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

    private static final int PANEL_WIDTH = 860;
    private static final int PANEL_HEIGHT = 660;
    private static final int PANEL_X = 420;
    private static final int PANEL_Y = 55;
    private static final float SLIDE_DISTANCE = PANEL_HEIGHT + 100.0f;

    private static final String QML_URI = "qrc:/Settings.qml";
    private static final String QT_APP_LIB_NAME = "settings_standalone";

    private WindowManager windowManager;
    private WindowManager.LayoutParams overlayParams;
    private FrameLayout overlayRoot;
    private QtQuickView qtQuickView;
    private TextView debugText;
    private boolean overlayAttached;
    private long activationSerial;

    private static SettingsOverlayService instance;

    @Override
    public void onCreate() {
        super.onCreate();
        instance = this;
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
        Intent activationIntent = new Intent(OverlayActivationReceiver.ACTION_ACTIVATE);
        activationIntent.setPackage(MANAGED_OVERLAY_PACKAGES[nextIndex]);
        activationIntent.putExtra(
                OverlayActivationReceiver.EXTRA_ACTIVE_PACKAGE,
                getPackageName());
        activationIntent.addFlags(Intent.FLAG_RECEIVER_FOREGROUND);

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
            Log.w(TAG, "Unable to deactivate another overlay", t);
            hideNextManagedOverlay(requestId, followingIndex);
        }
    }

    private void showOverlay() {
        if (overlayRoot != null && overlayAttached) {
            setOverlayActive(true);
            return;
        }
        if (windowManager == null
                || (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M
                    && !Settings.canDrawOverlays(this))) {
            Log.e(TAG, "Missing WindowManager or overlay permission");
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
        } catch (Throwable t) {
            Log.e(TAG, "Unable to create Settings overlay", t);
            hideOverlay();
        }
    }

    private void createOverlayView() {
        overlayRoot = new FrameLayout(this);
        overlayRoot.setClipChildren(true);
        overlayRoot.setClipToPadding(true);
        overlayRoot.setBackgroundColor(Color.TRANSPARENT);
        overlayRoot.setFocusable(true);
        overlayRoot.setFocusableInTouchMode(true);

        debugText = new TextView(this);
        debugText.setText("LOADING Settings.qml...");
        debugText.setTextColor(Color.WHITE);
        debugText.setTextSize(18);
        debugText.setGravity(Gravity.CENTER);
        debugText.setBackgroundColor(Color.argb(120, 0, 0, 0));
        debugText.setVisibility(View.GONE);

        qtQuickView = new QtQuickView(this, QML_URI, QT_APP_LIB_NAME);
        qtQuickView.setBackgroundColor(Color.TRANSPARENT);
        qtQuickView.setFocusable(true);
        qtQuickView.setFocusableInTouchMode(true);
        qtQuickView.setStatusChangeListener(new QtQmlStatusChangeListener() {
            @Override
            public void onStatusChanged(QtQmlStatus status, QtQuickViewContent content) {
                Log.i(TAG, "QtQuickView status=" + status);
                if (status == QtQmlStatus.READY) {
                    debugText.setVisibility(View.GONE);
                } else if (status == QtQmlStatus.ERROR) {
                    debugText.setText("Settings.qml LOAD ERROR");
                    debugText.setVisibility(View.VISIBLE);
                    debugText.bringToFront();
                }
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

    private WindowManager.LayoutParams createOverlayParams() {
        WindowManager.LayoutParams params = new WindowManager.LayoutParams(
                PANEL_WIDTH,
                PANEL_HEIGHT,
                WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
                WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                        | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS
                        | WindowManager.LayoutParams.FLAG_HARDWARE_ACCELERATED,
                PixelFormat.TRANSLUCENT);
        params.gravity = Gravity.TOP | Gravity.START;
        params.x = PANEL_X;
        params.y = PANEL_Y;
        params.setFitInsetsTypes(0);
        params.softInputMode = WindowManager.LayoutParams.SOFT_INPUT_ADJUST_PAN;
        params.layoutInDisplayCutoutMode =
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
        params.setTitle("NESG Settings Overlay");
        return params;
    }

    private void setOverlayActive(boolean active) {
        if (windowManager == null || overlayRoot == null || overlayParams == null
                || !overlayAttached) {
            return;
        }
        if (active) {
            overlayParams.flags &= ~WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE;
            overlayRoot.setFocusable(true);
            overlayRoot.setFocusableInTouchMode(true);
            qtQuickView.setFocusable(true);
            qtQuickView.setFocusableInTouchMode(true);
            qtQuickView.requestFocus();
            SystemOverlaySlideAnimator.show(
                    TAG, windowManager, overlayRoot, overlayParams, SLIDE_DISTANCE);
        } else {
            hideKeyboardAndReleaseFocus();
            overlayParams.flags |= WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE;
            SystemOverlaySlideAnimator.hide(
                    TAG, windowManager, overlayRoot, overlayParams, SLIDE_DISTANCE);
        }
    }

    private void hideKeyboardAndReleaseFocus() {
        if (qtQuickView != null) {
            qtQuickView.clearFocus();
        }
        InputMethodManager inputMethodManager =
                (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
        if (inputMethodManager != null && overlayRoot != null) {
            inputMethodManager.hideSoftInputFromWindow(
                    overlayRoot.getWindowToken(), 0);
        }
    }

    static void deactivateForAnotherOverlay(String activePackage) {
        SettingsOverlayService service = instance;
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
                Log.e(TAG, "Unable to remove Settings overlay", t);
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
