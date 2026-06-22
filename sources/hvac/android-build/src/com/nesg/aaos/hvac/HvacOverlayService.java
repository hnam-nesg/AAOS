package com.nesg.aaos.hvac;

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
import android.widget.FrameLayout;
import android.widget.TextView;

import com.nesg.aaos.overlay.SystemOverlaySlideAnimator;

import org.qtproject.qt.android.QtQmlStatus;
import org.qtproject.qt.android.QtQmlStatusChangeListener;
import org.qtproject.qt.android.QtQuickView;
import org.qtproject.qt.android.QtQuickViewContent;

public class HvacOverlayService extends Service {
    private static final String TAG = "HvacOverlayService";

    public static final String ACTION_SHOW = "com.nesg.aaos.hvac.action.SHOW";
    public static final String ACTION_HIDE = "com.nesg.aaos.hvac.action.HIDE";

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

    private static final String QML_URI = "qrc:/HVAC.qml";
    private static final String QT_APP_LIB_NAME = "hvac_standalone";

    private WindowManager windowManager;
    private WindowManager.LayoutParams overlayParams;

    private FrameLayout overlayRoot;
    private QtQuickView qtQuickView;
    private TextView debugText;

    private boolean overlayAttached = false;
    private long activationSerial = 0;

    private static HvacOverlayService instance;

    @Override
    public void onCreate() {
        super.onCreate();

        Log.i(TAG, "onCreate");
        instance = this;

        windowManager = (WindowManager) getSystemService(Context.WINDOW_SERVICE);

        if (windowManager != null) {
            Log.i(TAG, "WindowManager OK");
        } else {
            Log.e(TAG, "WindowManager null");
        }
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        String action = intent != null ? intent.getAction() : null;

        Log.i(TAG, "onStartCommand action=" + action + " startId=" + startId);

        if (ACTION_HIDE.equals(action)) {
            activationSerial++;
            setOverlayActive(false);
            return START_NOT_STICKY;
        }

        if (!ACTION_SHOW.equals(action)) {
            Log.w(TAG, "Ignoring missing or unknown action");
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
        final String targetPackage = MANAGED_OVERLAY_PACKAGES[nextIndex];
        Intent activationIntent = new Intent(OverlayActivationReceiver.ACTION_ACTIVATE);
        activationIntent.setPackage(targetPackage);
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
            Log.w(TAG, "Unable to deactivate overlay package " + targetPackage, t);
            hideNextManagedOverlay(requestId, followingIndex);
        }
    }

    private void showOverlay() {
        Log.i(TAG, "showOverlay called");

        if (overlayRoot != null && overlayAttached) {
            setOverlayActive(true);
            Log.i(TAG, "Existing overlay activated");
            return;
        }

        if (!canShowOverlay()) {
            return;
        }

        try {
            createAndAttachOverlay();
        } catch (Throwable t) {
            Log.e(TAG, "Failed to show QtQuickView overlay", t);
            showDebugFailure(t);
            hideOverlay();
            stopSelf();
        }
    }

    private boolean canShowOverlay() {
        if (windowManager == null) {
            Log.e(TAG, "WindowManager null");
            return false;
        }

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M && !Settings.canDrawOverlays(this)) {
            Log.e(TAG, "Missing overlay permission");
            return false;
        }

        return true;
    }

    private void createAndAttachOverlay() {
        createOverlayView();
        overlayParams = createOverlayParams();

        SystemOverlaySlideAnimator.prepareForAttach(
                overlayRoot, overlayParams, SLIDE_DISTANCE);
        windowManager.addView(overlayRoot, overlayParams);
        overlayAttached = true;
        overlayRoot.post(() -> setOverlayActive(true));

        Log.i(TAG, "Overlay with QtQuickView added OK");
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
        HvacOverlayService service = instance;
        if (service == null || service.getPackageName().equals(activePackage)) {
            return;
        }

        service.activationSerial++;
        service.setOverlayActive(false);
        Log.i(TAG, "Deactivated for " + activePackage);
    }

    private void createOverlayView() {
        overlayRoot = new FrameLayout(this);
        overlayRoot.setClipChildren(true);
        overlayRoot.setClipToPadding(true);
        overlayRoot.setBackgroundColor(Color.TRANSPARENT);

        debugText = new TextView(this);
        debugText.setText("LOADING HVAC.qml...");
        debugText.setTextColor(Color.WHITE);
        debugText.setTextSize(18);
        debugText.setGravity(Gravity.CENTER);
        debugText.setBackgroundColor(Color.argb(120, 0, 0, 0));
        debugText.setVisibility(View.GONE);

        Log.i(TAG, "Create QtQuickView qmlUri=" + QML_URI
                + " appName=" + QT_APP_LIB_NAME);

        qtQuickView = new QtQuickView(this, QML_URI, QT_APP_LIB_NAME);
        qtQuickView.setBackgroundColor(Color.TRANSPARENT);

        qtQuickView.setStatusChangeListener(new QtQmlStatusChangeListener() {
            @Override
            public void onStatusChanged(QtQmlStatus status, QtQuickViewContent content) {
                Log.i(TAG, "QtQuickView status=" + status);

                if (status == QtQmlStatus.READY) {
                    debugText.setVisibility(View.GONE);
                } else if (status == QtQmlStatus.ERROR) {
                    debugText.setText("HVAC.qml LOAD ERROR\nCheck logcat for details");
                    debugText.setVisibility(View.VISIBLE);
                    debugText.bringToFront();
                }
            }
        });

        overlayRoot.addView(
                qtQuickView,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT
                )
        );

        overlayRoot.addView(
                debugText,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT
                )
        );
    }

    private WindowManager.LayoutParams createOverlayParams() {
        WindowManager.LayoutParams lp = new WindowManager.LayoutParams(
                PANEL_WIDTH,
                PANEL_HEIGHT,
                WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE
                        | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                        | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS
                        | WindowManager.LayoutParams.FLAG_HARDWARE_ACCELERATED,
                PixelFormat.TRANSLUCENT
        );

        lp.gravity = Gravity.TOP | Gravity.START;
        lp.x = PANEL_X;
        lp.y = PANEL_Y;
        lp.alpha = 1.0f;
        lp.dimAmount = 0.0f;
        lp.setFitInsetsTypes(0);
        lp.layoutInDisplayCutoutMode =
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
        lp.setTitle("NESG HVAC Overlay");

        return lp;
    }

    private void detachOverlayWindowOnly() {
        if (windowManager != null && overlayRoot != null && overlayAttached) {
            try {
                windowManager.removeViewImmediate(overlayRoot);
                Log.i(TAG, "detachOverlayWindowOnly OK");
            } catch (Throwable t) {
                Log.e(TAG, "detachOverlayWindowOnly failed", t);
            }
        }

        overlayAttached = false;
    }

    private void clearOverlayReferences() {
        overlayParams = null;
        qtQuickView = null;
        debugText = null;
        overlayRoot = null;
    }

    private void showDebugFailure(Throwable t) {
        if (debugText != null) {
            debugText.setText("QT QUICK VIEW FAILED\n" + t.getClass().getSimpleName());
            debugText.setVisibility(View.VISIBLE);
            debugText.bringToFront();
        }
    }

    private void hideOverlay() {
        Log.i(TAG, "hideOverlay");

        detachOverlayWindowOnly();
        clearOverlayReferences();
    }

    @Override
    public void onDestroy() {
        Log.i(TAG, "onDestroy");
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
