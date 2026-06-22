package com.nesg.aaos.settings;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class SettingsOverlayLauncherActivity extends Activity {
    private static final String TAG = "SettingsOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        try {
            Intent intent = new Intent(this, SettingsOverlayService.class);
            intent.setAction(SettingsOverlayService.ACTION_SHOW);
            startService(intent);
        } catch (Throwable t) {
            Log.e(TAG, "Unable to start Settings overlay", t);
        }

        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}
