package com.nesg.aaos.mediaplayer;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;

public class MediaPlayerOverlayLauncherActivity extends Activity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        showOverlay();
    }

    @Override
    protected void onNewIntent(Intent intent) {
        super.onNewIntent(intent);
        setIntent(intent);
        showOverlay();
    }

    private void showOverlay() {
        Intent serviceIntent = new Intent(this, MediaPlayerOverlayService.class);
        serviceIntent.setAction(MediaPlayerOverlayService.ACTION_SHOW);
        startService(serviceIntent);
        finish();
        overridePendingTransition(0, 0);
    }
}
