#!/usr/bin/env bash
set -euo pipefail

AOSP="$HOME/aaos-rpi5-android16"
BT="/home/nesg/Android/Sdk/build-tools/36.0.0"

PKG="com.nesg.aaos.mediaplayer"

APK_IN="/home/nesg/aaos-apps/mediaplayer/android-build/mediaplayer_standalone.apk"
APK_ALIGNED="/tmp/mediaplayer-aligned.apk"
APK_SIGNED="/tmp/mediaplayer-platform.apk"

ZIPALIGN="$BT/zipalign"
APKSIGNER="$BT/apksigner"

PLATFORM_KEY="$AOSP/build/make/target/product/security/platform.pk8"
PLATFORM_CERT="$AOSP/build/make/target/product/security/platform.x509.pem"

echo "== Check files =="

[ -f "$APK_IN" ] || { echo "APK input not found: $APK_IN"; exit 1; }
[ -f "$ZIPALIGN" ] || { echo "zipalign not found: $ZIPALIGN"; exit 1; }
[ -f "$APKSIGNER" ] || { echo "apksigner not found: $APKSIGNER"; exit 1; }
[ -f "$PLATFORM_KEY" ] || { echo "platform.pk8 not found: $PLATFORM_KEY"; exit 1; }
[ -f "$PLATFORM_CERT" ] || { echo "platform.x509.pem not found: $PLATFORM_CERT"; exit 1; }
command -v adb >/dev/null || { echo "adb not found in PATH"; exit 1; }

if [ -n "${ADB_CONNECT:-}" ]; then
    echo "== ADB connect $ADB_CONNECT =="
    adb connect "$ADB_CONNECT"
fi

echo "== Check adb device =="
adb get-state >/dev/null

echo "== Clean old temp APKs =="
rm -f "$APK_ALIGNED" "$APK_SIGNED"

echo "== Zipalign MediaPlayer APK =="
"$ZIPALIGN" -f 4 "$APK_IN" "$APK_ALIGNED"

echo "== Sign MediaPlayer APK with platform key =="
"$APKSIGNER" sign \
    --key "$PLATFORM_KEY" \
    --cert "$PLATFORM_CERT" \
    --out "$APK_SIGNED" \
    "$APK_ALIGNED"

echo "== Verify signed APK =="
"$APKSIGNER" verify --verbose "$APK_SIGNED"

echo "== Get current Android user =="
USER_ID=$(adb shell am get-current-user | tr -d '\r')
echo "USER_ID=$USER_ID"

echo "== Force stop old MediaPlayer =="
adb shell am force-stop --user "$USER_ID" "$PKG" || true

echo "== Install MediaPlayer platform signed APK =="
adb install --no-incremental -r -g --user "$USER_ID" "$APK_SIGNED"

echo "== Allow overlay appop =="
adb shell appops set --user "$USER_ID" "$PKG" SYSTEM_ALERT_WINDOW allow || true
adb shell appops get --user "$USER_ID" "$PKG" SYSTEM_ALERT_WINDOW || true

echo "== Check package path =="
adb shell pm path "$PKG"

echo "== Launch MediaPlayer =="
adb shell am start -W --user "$USER_ID" --display 0 -n "$PKG/com.nesg.aaos.mediaplayer.MediaPlayerOverlayLauncherActivity"

echo "== Current focus =="
adb shell dumpsys window | grep -iE "mCurrentFocus|mFocusedApp" || true

echo "== Done =="
