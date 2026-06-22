package com.nesg.aaos.mediaplayer;

import android.annotation.SuppressLint;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothManager;
import android.bluetooth.BluetoothProfile;
import android.content.ComponentName;
import android.content.Context;
import android.graphics.Bitmap;
import android.media.AudioManager;
import android.media.MediaMetadata;
import android.media.browse.MediaBrowser;
import android.media.session.MediaController;
import android.media.session.PlaybackState;
import android.net.Uri;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.text.TextUtils;
import android.util.Log;

import org.json.JSONException;
import org.json.JSONObject;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;

public final class BluetoothMediaBridge {
    private static final String TAG = "BluetoothMediaBridge";
    private static final ComponentName BLUETOOTH_MEDIA_SERVICE = new ComponentName(
            "com.android.bluetooth",
            "com.android.bluetooth.avrcpcontroller.BluetoothMediaBrowserService");
    private static final int PROFILE_A2DP_SINK = 11;
    private static final long ARTWORK_DEFER_AFTER_TRACK_CHANGE_MS = 350L;
    private static final long ARTWORK_REFRESH_AFTER_TRACK_CHANGE_MS = 2500L;
    private static final long ARTWORK_REFRESH_BUCKET_MS = 400L;

    private final Context context;
    private final Handler mainHandler = new Handler(Looper.getMainLooper());
    private final AudioManager audioManager;
    private final BluetoothAdapter bluetoothAdapter;

    private MediaBrowser browser;
    private MediaController controller;
    private String errorMessage = "";
    private String cachedArtworkKey = "";
    private String cachedArtworkUrl = "";
    private String currentTrackKey = "";
    private long trackChangedAtMs = 0L;
    private int artworkRefreshGeneration = 0;
    private final Runnable browserConnectRunnable = this::connectBrowser;

    private final MediaController.Callback controllerCallback =
            new MediaController.Callback() {
                @Override
                public void onSessionDestroyed() {
                    synchronized (BluetoothMediaBridge.this) {
                        controller = null;
                    }
                    scheduleReconnect();
                }
            };

    private final MediaBrowser.ConnectionCallback connectionCallback =
            new MediaBrowser.ConnectionCallback() {
                @Override
                public void onConnected() {
                    synchronized (BluetoothMediaBridge.this) {
                        try {
                            controller = new MediaController(
                                    context, browser.getSessionToken());
                            controller.registerCallback(controllerCallback, mainHandler);
                            errorMessage = "";
                            Log.i(TAG, "Connected to Bluetooth media session");
                        } catch (Throwable error) {
                            controller = null;
                            errorMessage = describe(error);
                            Log.e(TAG, "Unable to create MediaController", error);
                        }
                    }
                }

                @Override
                public void onConnectionSuspended() {
                    synchronized (BluetoothMediaBridge.this) {
                        controller = null;
                        errorMessage = "Kết nối dịch vụ nhạc Bluetooth bị tạm dừng";
                    }
                    scheduleReconnect();
                }

                @Override
                public void onConnectionFailed() {
                    synchronized (BluetoothMediaBridge.this) {
                        controller = null;
                        errorMessage = "Không thể kết nối dịch vụ nhạc Bluetooth";
                    }
                    scheduleReconnect();
                }
            };

    public BluetoothMediaBridge(Context sourceContext) {
        context = sourceContext.getApplicationContext();
        audioManager = (AudioManager) context.getSystemService(Context.AUDIO_SERVICE);
        BluetoothManager manager =
                (BluetoothManager) context.getSystemService(Context.BLUETOOTH_SERVICE);
        bluetoothAdapter = manager != null ? manager.getAdapter() : null;
        mainHandler.post(browserConnectRunnable);
    }

    public synchronized String getSnapshot() {
        JSONObject root = new JSONObject();
        try {
            MediaController currentController = controller;
            MediaMetadata metadata =
                    currentController != null ? currentController.getMetadata() : null;
            PlaybackState playback =
                    currentController != null ? currentController.getPlaybackState() : null;
            String status = playbackStatus(playback);
            String title = metadataString(
                    metadata, MediaMetadata.METADATA_KEY_TITLE,
                    MediaMetadata.METADATA_KEY_DISPLAY_TITLE);
            String artist = metadataString(
                    metadata, MediaMetadata.METADATA_KEY_ARTIST,
                    MediaMetadata.METADATA_KEY_ALBUM_ARTIST);
            String album = metadataString(
                    metadata, MediaMetadata.METADATA_KEY_ALBUM, null);
            long duration = metadata != null
                    ? metadata.getLong(MediaMetadata.METADATA_KEY_DURATION) : 0L;
            updateTrackIdentity(trackIdentity(metadata, title, artist, album, duration));
            String artworkUrl = cacheArtwork(metadata);
            boolean connected = currentController != null
                    || isBluetoothAudioConnected()
                    || hasMedia(status, title, artist, album, artworkUrl, duration);

            root.put("connected", connected);
            root.put("sessionReady", currentController != null);
            root.put("status", status);
            root.put("position", playbackPosition(playback));
            root.put("title", title);
            root.put("artist", artist);
            root.put("album", album);
            root.put("duration", duration);
            root.put("artworkUrl", artworkUrl);
            root.put("repeatMode", "off");
            root.put("shuffle", false);
            root.put("volume", volume());
            root.put("muted", muted());
            root.put("error", errorMessage);
        } catch (Throwable error) {
            errorMessage = describe(error);
            putSafe(root, "connected", false);
            putSafe(root, "error", errorMessage);
            Log.e(TAG, "getSnapshot failed", error);
        }
        return root.toString();
    }

    public void play() {
        withTransport(MediaController.TransportControls::play);
    }

    public void pause() {
        withTransport(MediaController.TransportControls::pause);
    }

    public void stop() {
        withTransport(MediaController.TransportControls::stop);
    }

    public void next() {
        withTransport(MediaController.TransportControls::skipToNext);
    }

    public void previous() {
        withTransport(MediaController.TransportControls::skipToPrevious);
    }

    public void seekTo(long positionMs) {
        withTransport(controls -> controls.seekTo(Math.max(0L, positionMs)));
    }

    public synchronized void setRepeatMode(String mode) {
        // Framework MediaController does not expose repeat mode. AVRCP transport
        // playback remains fully functional; this value is kept for QML API
        // compatibility with the previous backend.
    }

    public synchronized void setShuffle(boolean enabled) {
        // See setRepeatMode().
    }

    public synchronized double volume() {
        if (audioManager == null) {
            return 0.0;
        }
        int maximum = audioManager.getStreamMaxVolume(AudioManager.STREAM_MUSIC);
        int current = audioManager.getStreamVolume(AudioManager.STREAM_MUSIC);
        return maximum > 0 ? (double) current / maximum : 0.0;
    }

    public synchronized boolean muted() {
        return audioManager != null
                && audioManager.isStreamMute(AudioManager.STREAM_MUSIC);
    }

    public synchronized void setVolume(double value) {
        if (audioManager == null) {
            return;
        }
        int maximum = audioManager.getStreamMaxVolume(AudioManager.STREAM_MUSIC);
        int target = (int) Math.round(Math.max(0.0, Math.min(1.0, value)) * maximum);
        audioManager.setStreamVolume(
                AudioManager.STREAM_MUSIC, target, AudioManager.FLAG_SHOW_UI);
    }

    public synchronized void setMuted(boolean muted) {
        if (audioManager == null) {
            return;
        }
        audioManager.adjustStreamVolume(
                AudioManager.STREAM_MUSIC,
                muted ? AudioManager.ADJUST_MUTE : AudioManager.ADJUST_UNMUTE,
                0);
    }

    private void connectBrowser() {
        synchronized (this) {
            if (browser != null && (browser.isConnected() || controller != null)) {
                return;
            }
            try {
                if (browser != null) {
                    browser.disconnect();
                }
                browser = new MediaBrowser(
                        context, BLUETOOTH_MEDIA_SERVICE, connectionCallback, null);
                browser.connect();
                Log.i(TAG, "Connecting to BluetoothMediaBrowserService");
            } catch (Throwable error) {
                browser = null;
                controller = null;
                errorMessage = describe(error);
                Log.e(TAG, "MediaBrowser connect failed", error);
                scheduleReconnect();
            }
        }
    }

    private void scheduleReconnect() {
        mainHandler.removeCallbacks(browserConnectRunnable);
        mainHandler.postDelayed(browserConnectRunnable, 2000);
    }

    private synchronized void withTransport(TransportAction action) {
        if (controller == null) {
            errorMessage = "Chưa có phiên phát nhạc Bluetooth";
            mainHandler.post(browserConnectRunnable);
            return;
        }
        try {
            action.run(controller.getTransportControls());
            errorMessage = "";
        } catch (Throwable error) {
            errorMessage = describe(error);
            Log.e(TAG, "Media transport command failed", error);
        }
    }

    @SuppressLint("MissingPermission")
    private boolean isBluetoothAudioConnected() {
        try {
            return bluetoothAdapter != null
                    && bluetoothAdapter.isEnabled()
                    && bluetoothAdapter.getProfileConnectionState(PROFILE_A2DP_SINK)
                            == BluetoothProfile.STATE_CONNECTED;
        } catch (Throwable error) {
            return false;
        }
    }

    private String cacheArtwork(MediaMetadata metadata) {
        if (metadata == null) {
            return "";
        }

        String uriString = firstNonEmpty(
                metadata.getString(MediaMetadata.METADATA_KEY_ALBUM_ART_URI),
                metadata.getString(MediaMetadata.METADATA_KEY_ART_URI),
                metadata.getString(MediaMetadata.METADATA_KEY_DISPLAY_ICON_URI));

        Bitmap bitmap = firstBitmap(metadata);
        if (TextUtils.isEmpty(uriString) && bitmap == null) {
            cachedArtworkKey = "";
            cachedArtworkUrl = "";
            return "";
        }

        String artworkKey = artworkIdentity(
                metadata, bitmap, uriString,
                metadata.getLong(MediaMetadata.METADATA_KEY_DURATION));
        long artworkAgeMs = SystemClock.elapsedRealtime() - trackChangedAtMs;
        boolean refreshingTrackArtwork = !TextUtils.isEmpty(currentTrackKey)
                && artworkAgeMs >= ARTWORK_DEFER_AFTER_TRACK_CHANGE_MS
                && artworkAgeMs < ARTWORK_REFRESH_AFTER_TRACK_CHANGE_MS;
        if (!TextUtils.isEmpty(currentTrackKey)
                && artworkAgeMs >= 0
                && artworkAgeMs < ARTWORK_DEFER_AFTER_TRACK_CHANGE_MS) {
            return "";
        }
        if (refreshingTrackArtwork) {
            artworkKey = artworkKey
                    + "|track=" + currentTrackKey
                    + "|refresh=" + artworkRefreshGeneration
                    + "|bucket=" + (artworkAgeMs / ARTWORK_REFRESH_BUCKET_MS);
        }
        if (artworkKey.equals(cachedArtworkKey) && !TextUtils.isEmpty(cachedArtworkUrl)) {
            return cachedArtworkUrl;
        }

        String fileName = "bluetooth_album_art_"
                + Integer.toHexString(artworkKey.hashCode())
                + (bitmap != null ? ".png" : ".img");
        File target = new File(context.getCacheDir(), fileName);
        try (FileOutputStream output = new FileOutputStream(target, false)) {
            if (bitmap != null) {
                if (!bitmap.compress(Bitmap.CompressFormat.PNG, 95, output)) {
                    return "";
                }
            } else {
                try (InputStream input =
                             context.getContentResolver().openInputStream(Uri.parse(uriString))) {
                    if (input == null) {
                        return "";
                    }
                    byte[] buffer = new byte[16 * 1024];
                    int read;
                    while ((read = input.read(buffer)) >= 0) {
                        output.write(buffer, 0, read);
                    }
                }
            }
            output.flush();
            cachedArtworkKey = artworkKey;
            cachedArtworkUrl = Uri.fromFile(target).toString();
            return cachedArtworkUrl;
        } catch (Throwable error) {
            Log.w(TAG, "Unable to cache Bluetooth cover art " + artworkKey, error);
            return uriString;
        }
    }

    private static Bitmap firstBitmap(MediaMetadata metadata) {
        Bitmap value = metadata.getBitmap(MediaMetadata.METADATA_KEY_ALBUM_ART);
        if (value == null) {
            value = metadata.getBitmap(MediaMetadata.METADATA_KEY_ART);
        }
        if (value == null) {
            value = metadata.getBitmap(MediaMetadata.METADATA_KEY_DISPLAY_ICON);
        }
        return value;
    }

    private void updateTrackIdentity(String nextTrackKey) {
        if (TextUtils.equals(currentTrackKey, nextTrackKey)) {
            return;
        }
        currentTrackKey = nextTrackKey;
        trackChangedAtMs = SystemClock.elapsedRealtime();
        artworkRefreshGeneration++;
        cachedArtworkKey = "";
        cachedArtworkUrl = "";
    }

    private static boolean hasMedia(
            String status, String title, String artist, String album,
            String artworkUrl, long duration) {
        return "playing".equals(status)
                || "paused".equals(status)
                || duration > 0L
                || !TextUtils.isEmpty(title)
                || !TextUtils.isEmpty(artist)
                || !TextUtils.isEmpty(album)
                || !TextUtils.isEmpty(artworkUrl);
    }

    private static String artworkIdentity(
            MediaMetadata metadata, Bitmap bitmap, String uriString, long duration) {
        StringBuilder builder = new StringBuilder();
        appendIdentityPart(builder, "mediaId",
                metadata.getString(MediaMetadata.METADATA_KEY_MEDIA_ID));
        appendIdentityPart(builder, "title",
                metadata.getString(MediaMetadata.METADATA_KEY_TITLE));
        appendIdentityPart(builder, "displayTitle",
                metadata.getString(MediaMetadata.METADATA_KEY_DISPLAY_TITLE));
        appendIdentityPart(builder, "artist",
                metadata.getString(MediaMetadata.METADATA_KEY_ARTIST));
        appendIdentityPart(builder, "albumArtist",
                metadata.getString(MediaMetadata.METADATA_KEY_ALBUM_ARTIST));
        appendIdentityPart(builder, "album",
                metadata.getString(MediaMetadata.METADATA_KEY_ALBUM));
        appendIdentityPart(builder, "uri", uriString);
        builder.append("|duration=").append(duration);
        if (bitmap != null) {
            builder.append("|bitmap=")
                    .append(bitmap.getGenerationId())
                    .append('|')
                    .append(bitmap.getWidth())
                    .append('x')
                    .append(bitmap.getHeight());
        }
        return builder.toString();
    }

    private static String trackIdentity(
            MediaMetadata metadata, String title, String artist, String album, long duration) {
        if (metadata == null) {
            return "";
        }
        String mediaId = metadata.getString(MediaMetadata.METADATA_KEY_MEDIA_ID);
        String displayTitle = metadata.getString(MediaMetadata.METADATA_KEY_DISPLAY_TITLE);
        if (TextUtils.isEmpty(mediaId)
                && TextUtils.isEmpty(title)
                && TextUtils.isEmpty(displayTitle)
                && TextUtils.isEmpty(artist)
                && TextUtils.isEmpty(album)
                && duration <= 0L) {
            return "";
        }
        return safe(mediaId) + "|"
                + safe(title) + "|"
                + safe(displayTitle) + "|"
                + safe(artist) + "|"
                + safe(album) + "|"
                + duration;
    }

    private static String safe(String value) {
        return value == null ? "" : value;
    }

    private static void appendIdentityPart(
            StringBuilder builder, String key, String value) {
        builder.append('|').append(key).append('=');
        if (value != null) {
            builder.append(value);
        }
    }

    private static long playbackPosition(PlaybackState state) {
        if (state == null) {
            return 0L;
        }
        long position = Math.max(0L, state.getPosition());
        if (state.getState() == PlaybackState.STATE_PLAYING
                && state.getLastPositionUpdateTime() > 0) {
            long elapsed = SystemClock.elapsedRealtime()
                    - state.getLastPositionUpdateTime();
            position += Math.round(elapsed * state.getPlaybackSpeed());
        }
        return Math.max(0L, position);
    }

    private static String playbackStatus(PlaybackState state) {
        if (state == null) {
            return "stopped";
        }
        switch (state.getState()) {
            case PlaybackState.STATE_PLAYING:
            case PlaybackState.STATE_FAST_FORWARDING:
            case PlaybackState.STATE_REWINDING:
            case PlaybackState.STATE_BUFFERING:
                return "playing";
            case PlaybackState.STATE_PAUSED:
                return "paused";
            default:
                return "stopped";
        }
    }

    private static String metadataString(
            MediaMetadata metadata, String primary, String fallback) {
        if (metadata == null) {
            return "";
        }
        String value = metadata.getString(primary);
        if (TextUtils.isEmpty(value) && fallback != null) {
            value = metadata.getString(fallback);
        }
        return value == null ? "" : value;
    }

    private static String firstNonEmpty(String... values) {
        for (String value : values) {
            if (!TextUtils.isEmpty(value)) {
                return value;
            }
        }
        return "";
    }

    private static String describe(Throwable error) {
        Throwable cause = error.getCause() != null ? error.getCause() : error;
        return TextUtils.isEmpty(cause.getMessage())
                ? cause.getClass().getSimpleName() : cause.getMessage();
    }

    private static void putSafe(JSONObject target, String key, Object value) {
        try {
            target.put(key, value);
        } catch (JSONException ignored) {
        }
    }

    private interface TransportAction {
        void run(MediaController.TransportControls controls);
    }
}
