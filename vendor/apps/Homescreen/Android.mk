LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := Homescreen
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_CLASS := APPS
LOCAL_MODULE_SUFFIX := $(COMMON_ANDROID_PACKAGE_SUFFIX)
LOCAL_SRC_FILES := Homescreen.apk

LOCAL_CERTIFICATE := platform
LOCAL_PRIVILEGED_MODULE := true
LOCAL_DEX_PREOPT := false
LOCAL_MULTILIB := 64

# Install the extracted Qt/JNI libraries in the app-specific native library
# directory: /system/priv-app/Homescreen/lib/arm64.
LOCAL_PREBUILT_JNI_LIBS := \
    $(call all-named-files-under,*.so,lib/arm64)

include $(BUILD_PREBUILT)
