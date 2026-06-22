package com.nesg.aaos.mirror;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

public class MirrorOverlayLauncherActivity extends Activity {
    private static final String TAG = "MirrorOverlayLauncher";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        Log.i(TAG, "onCreate: launching MirrorOverlayService");

        try {
            Intent intent = new Intent(this, MirrorOverlayService.class);
            intent.setAction(MirrorOverlayService.ACTION_SHOW);

            startService(intent);

            Log.i(TAG, "startService called OK");
        } catch (Throwable t) {
            Log.e(TAG, "startService failed", t);
        }

        // Service sở hữu overlay. Rời task ngay để Homescreen tiếp tục nhận input.
        finishAndRemoveTask();
        overridePendingTransition(0, 0);
    }
}
