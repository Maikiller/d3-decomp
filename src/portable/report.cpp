// Report (implementation). Contract: include/d3priv/report.hpp.

#include "d3priv/report.hpp"

#include <cstdarg>
#include <ctime>

namespace d3priv {

namespace {
// Our function active on the current thread (pointer to a stable literal; never
// allocated or freed here). Read by the crash handler on the thread itself.
thread_local const char* g_current = nullptr;
}  // namespace

bool Report::open(const std::string& path) {
    const std::lock_guard<std::mutex> lk(mu_);
    if (f_) std::fclose(f_);
    f_ = std::fopen(path.c_str(), "w");
    if (!f_) return false;
    std::fputs("# Relatório da Fase 0 (version.dll nossa). Horário local.\n", f_);
    std::fflush(f_);
    return true;
}

void Report::close() {
    const std::lock_guard<std::mutex> lk(mu_);
    if (f_) {
        std::fclose(f_);
        f_ = nullptr;
    }
}

void Report::line(const char* fmt, ...) {
    const std::lock_guard<std::mutex> lk(mu_);
    if (!f_) return;
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char ts[32];
    std::strftime(ts, sizeof ts, "%H:%M:%S", &tm);
    std::fprintf(f_, "%s ", ts);
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(f_, fmt, ap);
    va_end(ap);
    std::fputc('\n', f_);
    std::fflush(f_);
}

void Report::set_current(const char* nome) noexcept { g_current = nome; }
void Report::clear_current() noexcept { g_current = nullptr; }
const char* Report::current() const noexcept { return g_current; }

void Report::on_crash(const char* contexto) noexcept {
    // No mutex and no allocation: the thread crashed and the state may be inconsistent.
    if (!f_) return;
    std::fputs("\n### QUEDA ###\n", f_);
    if (contexto) {
        std::fputs("contexto: ", f_);
        std::fputs(contexto, f_);
        std::fputc('\n', f_);
    }
    std::fputs("funcao nossa ativa nesta thread: ", f_);
    std::fputs(g_current ? g_current : "(nenhuma)", f_);
    std::fputc('\n', f_);
    std::fflush(f_);
}

Report& report() {
    static Report r;
    return r;
}

}  // namespace d3priv
