package com.nesg.aaos.mediaplayer;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;

public class OverlayActivationReceiver extends BroadcastReceiver {
    public static final String ACTION_ACTIVATE =
            "com.nesg.aaos.overlay.action.ACTIVATE";
    public static final String EXTRA_ACTIVE_PACKAGE =
            "com.nesg.aaos.overlay.extra.ACTIVE_PACKAGE";

    @Override
    public void onReceive(Context context, Intent intent) {
        if (!ACTION_ACTIVATE.equals(intent.getAction())) {
            return;
        }
        MediaPlayerOverlayService.deactivateForAnotherOverlay(
                intent.getStringExtra(EXTRA_ACTIVE_PACKAGE));
    }
}
