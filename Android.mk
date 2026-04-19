LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := draw.sh

LOCAL_CFLAGS := -std=c++17 -D_GNU_SOURCE -fvisibility=hidden -DUSE_OPENGL \
	-ffunction-sections -fdata-sections \
	-Oz -fno-unwind-tables -fno-asynchronous-unwind-tables \
	-fomit-frame-pointer -fmerge-all-constants -fno-ident

LOCAL_CPPFLAGS := -std=c++17 -D_GNU_SOURCE -fvisibility=hidden -DUSE_OPENGL \
	-w -fpermissive -fexceptions \
	-ffunction-sections -fdata-sections \
	-fno-rtti

LOCAL_LDFLAGS := -Wl,--strip-all -Wl,--gc-sections -Wl,--exclude-libs,ALL \
	-Wl,--build-id=none -Wl,--hash-style=gnu \
	-pie -Wl,-z,relro -Wl,-z,now -Wl,-z,noexecstack

LOCAL_C_INCLUDES += $(LOCAL_PATH)/src
LOCAL_C_INCLUDES += $(LOCAL_PATH)/src/ui
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/fonts
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/fonts/weapon_icon
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal/ImGui
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal/ImGui/backends
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal/Android_draw
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal/Android_touch
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/internal/native_surface
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/draw
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/draw/ImGui
LOCAL_C_INCLUDES += $(LOCAL_PATH)/includes/draw/ImGui/backends

LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv3 -lc

LOCAL_SRC_FILES := \
	src/main.cpp \
	src/ui/menu.cpp \
	src/ui/bar.cpp \
	src/ui/cfg_manager.cpp \
	src/func/visuals.cpp \
	src/func/aimbot.cpp \
	src/func/functions.cpp \
	src/other/debug_log.cpp \
	src/protect/oxorany.cpp \
	includes/draw/Android_draw/draw.cpp \
	includes/draw/Android_touch/Touch.cpp \
	includes/draw/ImGui/imgui.cpp \
	includes/draw/ImGui/imgui_draw.cpp \
	includes/draw/ImGui/imgui_tables.cpp \
	includes/draw/ImGui/imgui_widgets.cpp \
	includes/draw/ImGui/backends/imgui_impl_android.cpp \
	includes/draw/ImGui/backends/imgui_impl_opengl3.cpp

include $(BUILD_EXECUTABLE)