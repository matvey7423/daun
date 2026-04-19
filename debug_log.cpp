#include "debug_log.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <mutex>

#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

namespace debuglog {
    namespace {
        std::mutex g_lock;
        int g_fd = -1;
        char g_log_path[512] = "/data/local/tmp/draw_debug.log";
        volatile sig_atomic_t g_crash_lock = 0;

        void write_raw(const char* text) noexcept {
            if (g_fd < 0 || text == nullptr) return;
            const size_t len = std::strlen(text);
            if (len == 0) return;
            (void)::write(g_fd, text, len);
            (void)::fsync(g_fd); // Force write to disk synchronously
        }

        void resolve_log_path() noexcept {
            char exe_path[512] = {};
            const ssize_t n = ::readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
            if (n <= 0) return;
            exe_path[n] = '\0';

            char* slash = std::strrchr(exe_path, '/');
            if (!slash) return;
            *(slash + 1) = '\0';

            std::snprintf(g_log_path, sizeof(g_log_path), "%sdraw_debug.log", exe_path);
        }

        const char* signal_name(int sig) noexcept {
            switch (sig) {
                case SIGSEGV: return "SIGSEGV";
                case SIGABRT: return "SIGABRT";
                case SIGBUS:  return "SIGBUS";
                case SIGILL:  return "SIGILL";
                case SIGFPE:  return "SIGFPE";
                case SIGTRAP: return "SIGTRAP";
                default:      return "UNKNOWN";
            }
        }

        void crash_handler(int sig) {
            if (g_crash_lock) {
                _exit(128 + sig);
            }
            g_crash_lock = 1;

            const char* name = signal_name(sig);
            char line[128] = {};
            std::snprintf(line, sizeof(line), "[CRASH] caught signal %s (%d)\n", name, sig);
            write_raw(line);
            
            ::signal(sig, SIG_DFL);
            ::kill(::getpid(), sig);
        }
    }

    void init() noexcept {
        std::lock_guard<std::mutex> guard(g_lock);
        if (g_fd >= 0) return;

        resolve_log_path();
        // Force /data/local/tmp location for emulator stability
        g_fd = ::open("/data/local/tmp/draw_debug.log", O_CREAT | O_WRONLY | O_APPEND, 0666);
        if (g_fd < 0) {
            g_fd = ::open(g_log_path, O_CREAT | O_WRONLY | O_APPEND, 0666);
        }
        if (g_fd < 0) return;

        std::time_t t = std::time(nullptr);
        char ts[64] = {};
        std::strftime(ts, sizeof(ts), "%H:%M:%S", std::localtime(&t));

        char line[256] = {};
        std::snprintf(line, sizeof(line), "\n[INIT] Log started at %s pid=%d path=%s\n", ts, static_cast<int>(::getpid()), g_log_path);
        write_raw(line);
    }

    void shutdown() noexcept {
        std::lock_guard<std::mutex> guard(g_lock);
        if (g_fd < 0) return;
        write_raw("[EXIT] Shutting down log\n");
        ::close(g_fd);
        g_fd = -1;
    }

    void install_crash_handlers() noexcept {
        ::signal(SIGSEGV, crash_handler);
        ::signal(SIGBUS, crash_handler);
        ::signal(SIGILL, crash_handler);
        ::signal(SIGFPE, crash_handler);
        ::signal(SIGTRAP, crash_handler);
    }

    void log(const char* fmt, ...) noexcept {
        std::lock_guard<std::mutex> guard(g_lock);
        if (g_fd < 0 || fmt == nullptr) return;

        char msg[768] = {};
        va_list args;
        va_start(args, fmt);
        std::vsnprintf(msg, sizeof(msg), fmt, args);
        va_end(args);

        write_raw(msg);
        write_raw("\n");
    }

    const char* file_path() noexcept {
        return g_log_path;
    }
}
