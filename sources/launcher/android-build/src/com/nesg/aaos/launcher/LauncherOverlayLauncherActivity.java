package com.nesg.aaos.launcher;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class LauncherOverlayLauncherActivity extends Activity {
    private static final String TAG = "LauncherOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        try {
            Intent intent = new Intent(this, LauncherOverlayService.class);
            intent.setAction(LauncherOverlayService.ACTION_SHOW);
            startService(intent);
            Log.i(TAG, "Launcher overlay requested");
        } catch (Throwable t) {
            Log.e(TAG, "Unable to start launcher overlay", t);
        }

        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}
