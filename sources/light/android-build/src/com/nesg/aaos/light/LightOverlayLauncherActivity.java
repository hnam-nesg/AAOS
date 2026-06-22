package com.nesg.aaos.light;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class LightOverlayLauncherActivity extends Activity {
    private static final String TAG = "LightOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        Log.i(TAG, "onCreate: launching LightOverlayService");

        try {
            Intent intent = new Intent(this, LightOverlayService.class);
            intent.setAction(LightOverlayService.ACTION_SHOW);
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
