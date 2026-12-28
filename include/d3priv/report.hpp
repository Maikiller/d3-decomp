#pragma once

// Phase 0 report, in a file, thread-safe. Records our functions
// in use, the counts and, on a crash, which of our functions was active on the
// thread that crashed. Portable (std only); the exception hook that calls on_crash()
// stays on the Windows side.

#include <cstdio>
#include <mutex>
#include <string>

namespace d3priv {

class Report {
public:
    // Opens in text mode, truncating; writes a header. false if it does not open.
    bool open(const std::string& path);
    void close();

    // One timestamped line, thread-safe (printf style).
    void line(const char* fmt, ...)
#if defined(__GNUC__)
        __attribute__((format(printf, 2, 3)))
#endif
        ;

    // Marks/clears our active function on THIS thread (cheap; no locking).
    void set_current(const char* nome) noexcept;
    void clear_current() noexcept;
    [[nodiscard]] const char* current() const noexcept;  // of the calling thread

    // Called by the exception handler, on the crashed thread: writes the active function
    // and flushes. Uses direct write/flush, without allocating.
    void on_crash(const char* contexto) noexcept;

private:
    std::mutex mu_;
    std::FILE* f_ = nullptr;
};

// Single instance used by the DLL.
Report& report();

}  // namespace d3priv
