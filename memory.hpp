#pragma once

#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cerrno>
#include <sys/uio.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include "../protect/oxorany.hpp"
#include "debug_log.hpp"

namespace proc {
    inline int pid = -1;
    inline uint64_t lib = 0;
    inline int mem_fd = -1;
    inline int mem_pid_open = -1;
}

inline void mem_close() noexcept {
    if (proc::mem_fd >= 0) {
        close(proc::mem_fd);
        proc::mem_fd = -1;
    }
    proc::mem_pid_open = -1;
}

inline void mem_ensure_open() noexcept {
    if (proc::pid <= 0) return;
    if (proc::mem_fd >= 0 && proc::mem_pid_open == proc::pid)
        return;
    mem_close();
    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/mem", proc::pid);
    proc::mem_fd = open(path, O_RDWR);
    if (proc::mem_fd < 0)
        proc::mem_fd = open(path, O_RDONLY);
    proc::mem_pid_open = proc::pid;
    if (proc::mem_fd < 0)
        debuglog::log("[MEM] open %s errno=%d (will try process_vm_*)", path, errno);
}

inline bool addr_valid(uint64_t a) { return a >= 0x10000000 && a < 0x7FFFFFFFFFFF; }

// Root: /proc/pid/mem (pread/pwrite) — same idea as function/jni/Memory.h. Fallback: process_vm_*.
inline bool mem_read(uint64_t a, void* b, size_t l) {
    if (proc::pid < 0 || !addr_valid(a) || l == 0 || b == nullptr) return false;
    mem_ensure_open();
    if (proc::mem_fd >= 0) {
        const ssize_t n = pread64(proc::mem_fd, b, l, static_cast<off64_t>(a));
        if (n == static_cast<ssize_t>(l))
            return true;
    }
    struct iovec loc = {b, l};
    struct iovec rem = {(void*)(uintptr_t)a, l};
    return process_vm_readv(proc::pid, &loc, 1, &rem, 1, 0) == (ssize_t)l;
}

inline bool mem_write(uint64_t a, const void* b, size_t l) {
    if (proc::pid < 0 || !addr_valid(a) || l == 0 || b == nullptr) return false;
    mem_ensure_open();
    if (proc::mem_fd >= 0) {
        const ssize_t n = pwrite64(proc::mem_fd, b, l, static_cast<off64_t>(a));
        if (n == static_cast<ssize_t>(l))
            return true;
    }
    struct iovec loc = {(void*)b, l};
    struct iovec rem = {(void*)(uintptr_t)a, l};
    return process_vm_writev(proc::pid, &loc, 1, &rem, 1, 0) == (ssize_t)l;
}

template<typename T> inline T rpm(uint64_t a) { T v{}; mem_read(a, &v, sizeof(T)); return v; }
template<typename T> inline bool wpm(uint64_t a, const T& d) { return mem_write(a, &d, sizeof(T)); }

inline int get_pid(const char* target = "com.axlebolt.standoff2") {
    DIR* dir = opendir("/proc");
    if (!dir) return -1;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (!isdigit(static_cast<unsigned char>(entry->d_name[0])))
            continue;
        if (entry->d_type != DT_DIR && entry->d_type != DT_UNKNOWN)
            continue;
        int pid = atoi(entry->d_name);
        if (pid <= 0) continue;

        char cmd_path[256];
        snprintf(cmd_path, sizeof(cmd_path), "/proc/%d/cmdline", pid);
        FILE* f = fopen(cmd_path, "rb");
        if (!f) continue;

        char cmd[512] = {0};
        const size_t n = fread(cmd, 1, sizeof(cmd) - 1, f);
        fclose(f);
        if (n == 0) continue;

        if (strstr(cmd, target)) {
            closedir(dir);
            return pid;
        }
    }
    closedir(dir);
    return -1;
}

// Il2CPP: same heuristic as function/jni/ProcessHelper.h — prefer first r--p slice (< ~81MB), else first match.
inline uint64_t get_lib(const char* lib_name = "libil2cpp.so") {
    if (proc::pid <= 0) return 0;

    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/maps", proc::pid);
    FILE* f = fopen(path, "r");
    if (!f) {
        debuglog::log("[MEM] fopen %s failed errno=%d", path, errno);
        return 0;
    }

    char line[1024];
    uint64_t preferred = 0;
    uint64_t fallback = 0;

    while (fgets(line, sizeof(line), f)) {
        if (!strstr(line, lib_name))
            continue;

        unsigned long long start = 0, end = 0;
        if (sscanf(line, "%llx-%llx", &start, &end) < 2)
            continue;

        const uint64_t s = static_cast<uint64_t>(start);
        const uint64_t e = static_cast<uint64_t>(end);
        const uint64_t sz = (e > s) ? (e - s) : 0;

        if (fallback == 0)
            fallback = s;

        if (strstr(line, "r--p") && sz > 0 && sz < 0x5100000ULL) {
            preferred = s;
            break;
        }
    }
    fclose(f);

    const uint64_t base = preferred ? preferred : fallback;
    if (base == 0)
        debuglog::log("[MEM] %s not found in maps pid=%d", lib_name, proc::pid);
    else
        debuglog::log("[MEM] %s base=0x%llx pid=%d (%s)",
                      lib_name,
                      static_cast<unsigned long long>(base),
                      proc::pid,
                      preferred ? "r--p" : "fallback");
    return base;
}

namespace game {
    inline bool valid() {
        if (proc::pid <= 0) {
            mem_close();
            proc::pid = get_pid();
            if (proc::pid <= 0) return false;
        }
        if (proc::lib == 0) {
            proc::lib = get_lib("libil2cpp.so");
        }
        return proc::lib != 0;
    }
    inline void init() {
        mem_close();
        proc::pid = get_pid();
        proc::lib = 0;
        if (proc::pid > 0)
            proc::lib = get_lib("libil2cpp.so");
        if (proc::pid <= 0)
            debuglog::log("[GAME] init: game pid not found");
        else if (proc::lib == 0)
            debuglog::log("[GAME] init: pid=%d lib=0 (cannot resolve libil2cpp.so — need root / readable /proc/%d/maps)",
                          proc::pid, proc::pid);
        else
            debuglog::log("[GAME] init: pid=%d lib=0x%llx", proc::pid, static_cast<unsigned long long>(proc::lib));
    }

    // Optional refresh each tick (was missing; keeps lib base if maps reload)
    inline void check_lib(uint64_t /*player_manager*/) noexcept {
        if (proc::pid > 0 && proc::lib == 0)
            proc::lib = get_lib("libil2cpp.so");
    }
}
