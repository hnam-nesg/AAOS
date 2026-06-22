package com.nesg.aaos.hvac;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class HvacOverlayLauncherActivity extends Activity {
    private static final String TAG = "HvacOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        Log.i(TAG, "onCreate: launching HvacOverlayService");

        try {
            Intent intent = new Intent(this, HvacOverlayService.class);
            intent.setAction(HvacOverlayService.ACTION_SHOW);

            startService(intent);

            Log.i(TAG, "startService called OK");
        } catch (Throwable t) {
            Log.e(TAG, "startService failed", t);
        }

        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}