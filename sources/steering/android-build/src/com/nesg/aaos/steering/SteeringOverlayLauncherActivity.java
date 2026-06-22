package com.nesg.aaos.steering;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class SteeringOverlayLauncherActivity extends Activity {
    private static final String TAG = "SteeringOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        Log.i(TAG, "onCreate: launching SteeringOverlayService");

        try {
            Intent intent = new Intent(this, SteeringOverlayService.class);
            intent.setAction(SteeringOverlayService.ACTION_SHOW);
            startService(intent);
            Log.i(TAG, "startService called OK");
        } catch (Throwable t) {
            Log.e(TAG, "startService failed", t);
        }

        // Service sở hữu overlay. Activity thoát ngay để Homescreen tiếp tục nhận input.
        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}
