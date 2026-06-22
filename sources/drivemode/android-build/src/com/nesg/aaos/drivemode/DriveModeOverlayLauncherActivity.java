package com.nesg.aaos.drivemode;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class DriveModeOverlayLauncherActivity extends Activity {
    private static final String TAG = "DriveModeOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        Log.i(TAG, "onCreate: launching DriveModeOverlayService");

        try {
            Intent intent = new Intent(this, DriveModeOverlayService.class);
            intent.setAction(DriveModeOverlayService.ACTION_SHOW);

            startService(intent);

            Log.i(TAG, "startService called OK");
        } catch (Throwable t) {
            Log.e(TAG, "startService failed", t);
        }

        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}