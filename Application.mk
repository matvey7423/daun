APP_ABI := arm64-v8a x86_64
# process_vm_readv / process_vm_writev require API 23+
APP_PLATFORM := android-23
APP_STL := c++_static
APP_CPPFLAGS += -std=c++17