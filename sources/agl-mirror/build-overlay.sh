#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
QT_ROOT="${QT_ROOT:-$HOME/Qt/6.11.1}"
QT_ANDROID_JAR="$QT_ROOT/android_arm64_v8a/jar/Qt6Android.jar"
QT_DISPLAY_MANAGER_SOURCE="$QT_ROOT/Src/qtbase/src/android/jar/src/org/qtproject/qt/android/QtDisplayManager.java"
QT_WINDOW_SOURCE="$QT_ROOT/Src/qtbase/src/android/jar/src/org/qtproject/qt/android/QtWindow.java"
ANDROID_JAR="${ANDROID_JAR:-$HOME/Android/Sdk/platforms/android-36/android.jar}"
ANDROID_BUILD="$ROOT/android-build"
PATCH_WORK="$(mktemp -d)"

cleanup() {
    rm -rf "$PATCH_WORK"
}
trap cleanup EXIT

command -v javac >/dev/null
command -v jar >/dev/null

test -f "$QT_ANDROID_JAR"
test -f "$QT_DISPLAY_MANAGER_SOURCE"
test -f "$QT_WINDOW_SOURCE"
test -f "$ANDROID_JAR"

cmake --build "$ROOT" --target apk --parallel

PATCH_SOURCE="$PATCH_WORK/org/qtproject/qt/android/QtDisplayManager.java"
PATCH_WINDOW_SOURCE="$PATCH_WORK/org/qtproject/qt/android/QtWindow.java"
PATCH_CLASSES="$PATCH_WORK/classes"
PATCHED_JAR="$PATCH_WORK/Qt6Android.jar"

mkdir -p "$(dirname "$PATCH_SOURCE")" "$PATCH_CLASSES"

# Qt 6.11.1 casts every Context to Activity here. QtQuickView hosted by a
# Service therefore crashes before rendering. Preserve the Activity path and
# use DisplayManager for Service contexts.
sed \
    's/Activity activity = (Activity) context;/Activity activity = context instanceof Activity ? (Activity) context : null;/' \
    "$QT_DISPLAY_MANAGER_SOURCE" > "$PATCH_SOURCE"

# Qt service embedding intentionally has no QtEditText, but Qt 6.11.1 still
# dereferences it on the first touch event.
sed \
    's/if (!m_editTextFocusInitialized) {/if (!m_editTextFocusInitialized \&\& m_editText != null) {/' \
    "$QT_WINDOW_SOURCE" > "$PATCH_WINDOW_SOURCE"

javac \
    -source 17 \
    -target 17 \
    -classpath "$ANDROID_JAR:$QT_ANDROID_JAR" \
    -d "$PATCH_CLASSES" \
    "$PATCH_SOURCE" \
    "$PATCH_WINDOW_SOURCE"

cp "$QT_ANDROID_JAR" "$PATCHED_JAR"
jar uf "$PATCHED_JAR" \
    -C "$PATCH_CLASSES" org/qtproject/qt/android/QtDisplayManager.class \
    -C "$PATCH_CLASSES" 'org/qtproject/qt/android/QtDisplayManager$1.class' \
    -C "$PATCH_CLASSES" org/qtproject/qt/android/QtWindow.class

cp "$PATCHED_JAR" "$ANDROID_BUILD/libs/Qt6Android.jar"

(
    cd "$ANDROID_BUILD"
    ./gradlew clean assembleDebug
)

cp \
    "$ANDROID_BUILD/build/outputs/apk/debug/android-build-debug.apk" \
    "$ANDROID_BUILD/mirror_standalone.apk"

echo "Built overlay APK: $ANDROID_BUILD/mirror_standalone.apk"
