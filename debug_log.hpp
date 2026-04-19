#pragma once

namespace debuglog {
    void init() noexcept;
    void shutdown() noexcept;
    void install_crash_handlers() noexcept;
    void log(const char* fmt, ...) noexcept;
    const char* file_path() noexcept;
}

