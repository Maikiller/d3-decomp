// Generic native runner: maps the exe at 0x140000000, calls the ORIGINAL function of
// each line of src/win/funcoes.lista and compares the bits with our d3priv::.
// The per-function routines are generated (tests/generated/runner_glue.inc).
// Only works for pure functions (NATIVO purity: no import/gs/.data/call).
//
// Usage: orig_runner <exe> [N] [--seed S]
//   N common cases per function (default 1000000) + N/2 extremes for those with float.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno -Iinclude -I.
//   tools/orig_runner.cpp src/portable/{math_anim,crc32,hash_nome}.cpp
#include "d3priv/crc32.hpp"
#include "d3priv/hash_nome.hpp"
#include "d3priv/math_anim.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

namespace {

constexpr std::size_t kMaxBytes = 256;  // bytes domain: 0..256
constexpr std::size_t kMaxNome = 32;    // name domain: 1..31 chars + \0

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - 0x140000000ull); }

    // Same technique as tests/nativo/math_nativo.cpp: copies the sections to the real VA.
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { std::uint32_t x; std::memcpy(&x, &d[o], 4); return x; };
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
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

// Result of ONE case.
struct Res {
    bool dif = false, nan = false;
    // Equal bits; NaN on both sides with different contents is only noted.
    void floats(const float* p, const float* q, int n) {
        for (int i = 0; i < n; i++) {
            if (std::memcmp(p + i, q + i, 4) == 0) continue;
            if (std::isnan(p[i]) && std::isnan(q[i])) nan = true;
            else dif = true;
        }
    }
};

struct Stats {
    long casos = 0, difs = 0, nan_only = 0;
    void soma(const Res& r) {
        casos++;
        if (r.dif) difs++;
        else if (r.nan) nan_only++;
    }
};

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;  // swaps the floats of all domains for the special pool

    explicit Rng(std::uint64_t seed) : g(seed) {}

    float uniforme(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }

    // Half from the special pool (the same as math_nativo), half any bits.
    float especial() {
        static const std::uint32_t esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000,
            0xff800000, 0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff,
            0x800000, 0x7f7fffff, 0x34000000};
        const std::uint32_t u = (g() & 1) ? esp[g() % 16] : static_cast<std::uint32_t>(g());
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
    float escalar01() { return extremo ? especial() : uniforme(0, 1); }
    float escalar() {
        if (extremo) return especial();
        const auto u = static_cast<std::uint32_t>(g());
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
    void quaisquer(float* p, int n) {
        for (int i = 0; i < n; i++) p[i] = escalar();
    }
    void quat(float* p) {
        if (extremo) return quaisquer(p, 4);
        float s = 0;
        for (int i = 0; i < 4; i++) { p[i] = uniforme(-1, 1); s += p[i] * p[i]; }
        s = std::sqrt(s);
        for (int i = 0; i < 4; i++) p[i] /= s;
    }
    void rotmat(float* m) {
        if (extremo) return quaisquer(m, 9);
        float q[4];
        quat(q);
        const float x = q[0], y = q[1], z = q[2], h = q[3];
        const float M[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + h * z), 2 * (x * z - h * y),
                            2 * (x * y - h * z), 1 - 2 * (x * x + z * z), 2 * (y * z + h * x),
                            2 * (x * z + h * y), 2 * (y * z - h * x), 1 - 2 * (x * x + y * y)};
        std::memcpy(m, M, sizeof M);
    }
    std::size_t tamanho() { return g() % (kMaxBytes + 1); }
    void bytes(unsigned char* p, std::size_t n) {
        for (std::size_t i = 0; i < n; i += 8) {
            const std::uint64_t u = g();
            std::memcpy(p + i, &u, std::min<std::size_t>(8, n - i));
        }
    }
    void nome(char* s) {
        const std::size_t n = 1 + g() % (kMaxNome - 1);
        for (std::size_t i = 0; i < n; i++) s[i] = static_cast<char>(0x20 + g() % 95);
        s[n] = '\0';
    }
};

struct Caso {
    const char* nome;
    const char* dominio;
    void (*roda)(const Arena&, Stats&, long, Rng&);
    bool floats;  // has float input/output: also runs the extremes pass
};

#include "tests/generated/runner_glue.inc"

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    long N = 1000000;
    std::uint64_t seed = 7;
    bool tem_n = false, ruim = false;
    auto numero = [&](const char* s) {
        char* fim;
        const unsigned long long v = std::strtoull(s, &fim, 10);
        if (*s < '0' || *s > '9' || *fim) ruim = true;
        return v;
    };
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0) {
            if (++i < argc) seed = numero(argv[i]);
            else ruim = true;
        } else if (!exe) {
            exe = argv[i];
        } else if (!tem_n) {
            N = static_cast<long>(numero(argv[i]));
            tem_n = true;
        } else {
            ruim = true;
        }
    }
    if (!exe || ruim || N <= 0) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S]\n", argv[0]);
        return 2;
    }

    Arena ar;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", exe);
        return 2;
    }

    Stats total;
    double segundos = 0;
    for (const Caso& c : CASOS) {
        Stats st;
        Rng rng(seed);  // per function: reproduces on its own
        const auto t0 = std::chrono::steady_clock::now();
        c.roda(ar, st, N, rng);
        if (c.floats) {
            rng.extremo = true;
            c.roda(ar, st, N / 2, rng);
        }
        const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("%s %s: %ld casos em %.3fs (%.2f Mcasos/s), %ld diferencas", c.nome, c.dominio,
                    st.casos, s, st.casos / s / 1e6, st.difs);
        if (c.floats) std::printf(" (%ld extremos; %ld so no conteudo do NaN)", st.casos - N, st.nan_only);
        std::printf("\n");
        total.casos += st.casos;
        total.difs += st.difs;
        total.nan_only += st.nan_only;
        segundos += s;
    }
    std::printf("TOTAL: %ld casos em %.3fs (%.2f Mcasos/s), %ld diferencas, %ld so no conteudo do NaN\n",
                total.casos, segundos, total.casos / segundos / 1e6, total.difs, total.nan_only);
    return total.difs ? 1 : 0;
}
