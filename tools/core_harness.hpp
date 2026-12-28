// PURE-CORE: common harness of the batch runners (pano_a, ...). Derived from
// tools/utila_runner.cpp, same criterion: whole buffer + return, bit for bit; NaN x NaN
// is only tolerated where the output is float. Differences: one process per function, IAT resolved
// by name and --so requires the exact name.
#ifndef D3PRIV_CORE_HARNESS_HPP
#define D3PRIV_CORE_HARNESS_HPP

#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <random>
#include <string>
#include <vector>

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define MS __attribute__((ms_abi))

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

MS double fmod_host(double a, double b) { return std::fmod(a, b); }
MS float powf_host(float a, float b) { return std::pow(a, b); }
MS float cosf_host(float a) { return std::cos(a); }
MS float sinf_host(float a) { return std::sin(a); }
MS float acosf_host(float a) { return std::acos(a); }
MS float atan2f_host(float a, float b) { return std::atan2(a, b); }
MS float sqrtf_host(float a) { return std::sqrt(a); }
MS float expf_host(float a) { return std::exp(a); }
MS float logf_host(float a) { return std::log(a); }
MS float log10f_host(float a) { return std::log10(a); }
MS float fmodf_host(float a, float b) { return std::fmod(a, b); }
MS float floorf_host(float a) { return std::floor(a); }
MS float ceilf_host(float a) { return std::ceil(a); }
MS void* memcpy_host(void* d, const void* s, u64 n) { return std::memmove(d, s, n); }
MS void* memset_host(void* d, int c, u64 n) { return std::memset(d, c, n); }
MS int memcmp_host(const void* a, const void* b, u64 n) { return std::memcmp(a, b, n); }
MS void import_proibido() {
    static const char m[] = "  import fora da lista chamado pela original\n";
    (void)!write(2, m, sizeof m - 1);
    _exit(99);
}

struct Arena {
    char* base = nullptr;
    void* at(u64 va) const { return base + (va - 0x140000000ull); }
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { u32 x; std::memcpy(&x, &d[o], 4); return x; };
        const std::size_t pe = r(0x3c), op = pe + 24;
        std::uint16_t ns, so;
        std::memcpy(&ns, &d[pe + 6], 2);
        std::memcpy(&so, &d[pe + 20], 2);
        void* m = mmap(reinterpret_cast<void*>(0x140000000ull), r(op + 56), PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (m != reinterpret_cast<void*>(0x140000000ull)) return false;
        base = static_cast<char*>(m);
        for (int i = 0; i < ns; i++) {
            const std::size_t s = op + so + 40 * i;
            std::memcpy(base + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
        }
        // IAT by name: host math/mem; any other import aborts the child.
        const std::map<std::string, void*> host = {
#define H(n, f) {n, reinterpret_cast<void*>(&f)}
            H("fmod", fmod_host), H("powf", powf_host), H("cosf", cosf_host), H("sinf", sinf_host),
            H("acosf", acosf_host), H("atan2f", atan2f_host), H("sqrtf", sqrtf_host),
            H("expf", expf_host), H("logf", logf_host), H("log10f", log10f_host), H("fmodf", fmodf_host),
            H("floorf", floorf_host), H("ceilf", ceilf_host), H("memcpy", memcpy_host),
            H("memmove", memcpy_host), H("memset", memset_host), H("memcmp", memcmp_host)};
#undef H
        auto m32 = [&](u64 rva) { u32 x; std::memcpy(&x, base + rva, 4); return x; };
        // the header is not mapped: the import directory comes from the file
        for (u64 d0 = r(op + 120); m32(d0 + 12) != 0; d0 += 20) {
            const u64 iat = m32(d0 + 16), ilt = m32(d0) ? m32(d0) : iat;
            for (u64 k = 0;; k += 8) {
                u64 e;
                std::memcpy(&e, base + ilt + k, 8);
                if (e == 0) break;
                void* f = reinterpret_cast<void*>(&import_proibido);
                if (!(e >> 63)) {
                    const auto it = host.find(base + e + 2);
                    if (it != host.end()) f = it->second;
                }
                std::memcpy(base + iat + k, &f, 8);
            }
        }
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

Arena ar;

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;
    explicit Rng(u64 s) : g(s) {}
    int n(int k) { return static_cast<int>(g() % static_cast<u64>(k)); }
    u32 w() { return static_cast<u32>(g()); }
    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    double unid(double a, double b) { return std::uniform_real_distribution<double>(a, b)(g); }
    float especial() {
        static const u32 esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000,
            0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff, 0x800000,
            0x7f7fffff, 0xff7fffff, 0x358637bd, 0x358637be, 0x358637bc, 0xb58637bd, 0x3f7fbe77,
            0xbf7fbe77, 0x3f000000, 0x4f000000, 0xcf000000, 0x5f000000};
        const u32 u = (g() & 1) ? esp[g() % 26] : w();
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
};

template <class T>
void poe(float* m, int palavra, T v) { std::memcpy(m + palavra, &v, sizeof v); }
template <class T>
T pega(const float* m, int palavra) { T v; std::memcpy(&v, m + palavra, sizeof v); return v; }
template <class T>
T* em(float* m, int palavra) { return reinterpret_cast<T*>(m + palavra); }
template <class T>
u64 cru(T v) { u64 r = 0; std::memcpy(&r, &v, sizeof v); return r; }

constexpr int kMax = 16384;  // words; only the first Args::usado count

struct Args {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    i64 i = 0, j = 0;
    float f[8] = {};
    double g[3] = {};
    int np = 0;
    int p[160];  // words that contain a pointer (stored as a byte offset)
    int usado = 512;
    void ptr(float* m, int palavra, int alvo_palavra) {
        poe<u64>(m, palavra, static_cast<u64>(alvo_palavra) * 4);
        p[np++] = palavra;
    }
};

enum Nan { ESTRITO, FLOAT, DUPLO };
enum Ret { INT, RF, RD };

long g_total_difs = 0;
int g_jobs = 8;
std::map<pid_t, std::string> g_filhos;

void espera_um() {
    int st = 0;
    const pid_t p = wait(&st);
    const auto it = g_filhos.find(p);
    if (it == g_filhos.end()) return;
    if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
        g_total_difs++;
        if (WIFSIGNALED(st) || WEXITSTATUS(st) != 1)
            std::printf("FALHA %s: filho terminou com status 0x%x\n", it->second.c_str(), st);
    }
    g_filhos.erase(it);
}
const char* g_filtro = nullptr;

void para_endereco(float* m, const Args& x, bool ida) {
    for (int k = 0; k < x.np; k++) {
        u64 v = pega<u64>(m, x.p[k]);
        const u64 base = reinterpret_cast<u64>(m);
        // null written by the function becomes ~0 (offset 0 is a valid pointer)
        if (ida) v = v == ~0ull ? 0 : v + base;
        else v = v == 0 ? ~0ull : v - base;
        poe(m, x.p[k], v);
    }
}

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, u64 seed, Gera gera, Orig o, Nossa nv, Nan modo, Ret rm = INT) {
    if (g_filtro && std::strcmp(nome, g_filtro) != 0) return;
    // One process per function: parallelizes and isolates an eventual crash.
    while (static_cast<int>(g_filhos.size()) >= g_jobs) espera_um();
    std::fflush(stdout);
    const pid_t pid = fork();
    if (pid < 0) { std::perror("fork"); std::exit(2); }
    if (pid > 0) { g_filhos[pid] = nome; return; }
    u64 h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    long casos = 0, difs = 0, nan_only = 0, nz = 0;
    int sujo = kMax;
    alignas(16) static float base[kMax], mo[kMax], mn[kMax];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < sujo; k++) base[k] = -7777.25f;
        Args x;
        gera(rng, base, x);
        sujo = std::max(sujo, x.usado);
        const std::size_t bytes = static_cast<std::size_t>(x.usado) * 4;
        std::memcpy(mo, base, bytes);
        std::memcpy(mn, base, bytes);
        para_endereco(mo, x, true);
        para_endereco(mn, x, true);
        u64 ro = o(mo, x), rn = nv(mn, x);
        para_endereco(mo, x, false);
        para_endereco(mn, x, false);
        bool dif = false, nan = false;
        if (ro != rn) {
            if (rm == RF && std::isnan(pega<float>(reinterpret_cast<float*>(&ro), 0)) &&
                std::isnan(pega<float>(reinterpret_cast<float*>(&rn), 0)))
                nan = true;
            else if (rm == RD && std::isnan(pega<double>(reinterpret_cast<float*>(&ro), 0)) &&
                     std::isnan(pega<double>(reinterpret_cast<float*>(&rn), 0)))
                nan = true;
            else dif = true;
        }
        if (ro != 0) nz++;
        int onde = -1;
        if (std::memcmp(mo, mn, bytes) != 0)
            for (int k = 0; k < x.usado; k++) {
                if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
                if (modo == FLOAT && std::isnan(mo[k]) && std::isnan(mn[k])) { nan = true; continue; }
                if (modo == DUPLO && std::isnan(pega<double>(mo, k & ~1)) &&
                    std::isnan(pega<double>(mn, k & ~1))) { nan = true; continue; }
                dif = true;
                if (onde < 0) onde = k;
            }
        casos++;
        if (dif) {
            if (difs < 4) {
                std::printf("  DIF %s caso=%ld ret=%llx/%llx mem[%d]=%08x/%08x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde,
                            onde >= 0 ? pega<u32>(mo, onde) : 0, onde >= 0 ? pega<u32>(mn, onde) : 0);
            }
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-32s casos=%ld difs=%ld nan_only=%ld ret!=0=%ld%%\n", nome, casos, difs, nan_only,
                casos ? nz * 100 / casos : 0);
    std::fflush(stdout);
    _exit(difs ? 1 : 0);
}

// Case with m (buffer) and x (Args) visible in the expressions of the original and ours.
#define CASO(nome, n, g, modo, rm, eo, en)                              \
    roda(nome, n, seed, g, [](float* m, const Args& x) -> u64 {         \
        (void)m; (void)x; return static_cast<u64>(eo); },               \
        [](float* m, const Args& x) -> u64 {                            \
        (void)m; (void)x; return static_cast<u64>(en); }, modo, rm)

// ---- generators ----
void bytes_rand(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(16) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
// float within the domain; in the extremes swaps some for specials
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(5) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
void vec(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0) for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(5) - 2);
}
int tam(Rng& r) { return r.n(8) == 0 ? r.n(400) : r.n(101); }
void estado_rng(Rng& r, float* m, int palavra) {
    poe(m, palavra, r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
    poe(m, palavra + 1, r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
i64 rel(const float* m, const void* p) {
    return p ? reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(m) + 1 : 0;
}
void quat(Rng& r, float* m, int w) {
    vec(r, m, w, 4, 1.0f);
    if (r.n(4)) {
        const float n = std::sqrt(m[w] * m[w] + m[w + 1] * m[w + 1] + m[w + 2] * m[w + 2] + m[w + 3] * m[w + 3]);
        if (n > 0) for (int k = 0; k < 4; k++) m[w + k] /= n;
    }
}
int principal(int argc, char** argv, void (*testes)(long, u64)) {
    const char* exe = nullptr;
    long N = 300000;
    u64 seed = 1;
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!std::strcmp(argv[i], "--so") && i + 1 < argc) g_filtro = argv[++i];
        else if (!std::strcmp(argv[i], "--jobs") && i + 1 < argc) g_jobs = std::max(1, std::atoi(argv[++i]));
        else if (!exe) exe = argv[i];
        else N = std::strtol(argv[i], nullptr, 0);
    }
    if (!exe || N <= 0) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--so nome] [--jobs J]\n", argv[0]);
        return 2;
    }
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", exe);
        return 2;
    }
    testes(N, seed);
    while (!g_filhos.empty()) espera_um();
    std::printf("TOTAL funcoes_com_dif=%ld seed=%llu N=%ld\n", g_total_difs, (unsigned long long)seed, N);
    return g_total_difs ? 1 : 0;
}

}  // namespace

#endif
