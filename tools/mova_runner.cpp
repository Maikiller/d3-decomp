// Phase 3 MOV-A: differential of the 14 functions of d3priv/mov_a.hpp against the
// originals of the exe mapped at 0x140000000.
//
// Usage: mova_runner <exe> [N] [--seed S]
//   N common cases per function (default 1000000) + N/2 extremes.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno -Iinclude
//   tools/mova_runner.cpp src/portable/{mov_a,math_anim}.cpp
#include "d3priv/mov_a.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

#define MS __attribute__((ms_abi))

namespace {

// Arena: same technique as tools/orig_runner.cpp.
struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - 0x140000000ull); }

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
    void um(float p, float q) { floats(&p, &q, 1); }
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
    bool extremo = false;  // swaps the floats for the special pool

    explicit Rng(std::uint64_t seed) : g(seed) {}

    unsigned um_em(unsigned n) { return static_cast<unsigned>(g() % n); }
    float uniforme(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    float especial() {
        // orig_runner pool + thresholds of these functions (1e-6, +-pi, 2pi, 16pi, 1, 50).
        static const std::uint32_t esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000,
            0xff800000, 0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff,
            0x800000, 0x7f7fffff, 0x34000000, 0x358637bd, 0x358637be, 0xb58637bd, 0x40490fdb,
            0xc0490fdb, 0x40c90fdb, 0x40c90fdc, 0x42490fdb, 0xc2490fdb, 0x42480000, 0xc2480000};
        constexpr unsigned n = sizeof esp / sizeof *esp;
        const std::uint32_t u = (g() & 1) ? esp[g() % n] : static_cast<std::uint32_t>(g());
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
    float val(float a, float b) { return extremo ? especial() : uniforme(a, b); }
    void vet(float* p, int n, float a, float b) {
        for (int i = 0; i < n; i++) p[i] = val(a, b);
    }
    // Unit vector (quaternion with n=4); in the extremes, any floats.
    void unit(float* p, int n) {
        if (extremo) return vet(p, n, 0, 0);
        float s = 0;
        for (int i = 0; i < n; i++) { p[i] = uniforme(-1, 1); s += p[i] * p[i]; }
        s = std::sqrt(s);
        for (int i = 0; i < n; i++) p[i] /= s;
    }
    float angulo() {
        if (extremo) return especial();
        switch (um_em(4)) {
            case 0: return uniforme(-7, 7);
            case 1: return uniforme(-60, 60);
            case 2: return uniforme(-1e6f, 1e6f);
            default: {  // neighborhood of the multiples of pi
                const float m = static_cast<float>(static_cast<int>(um_em(41)) - 20) * 3.14159274f;
                return m + uniforme(-1e-4f, 1e-4f);
            }
        }
    }
};

// Buffers with sentinel: also compares what should NOT be written.
struct Buf {
    float f[8];
    Buf() { std::memset(f, 0xA5, sizeof f); }
};

Arena ar;

template <class Fn>
Fn orig(std::uint64_t va) {
    return reinterpret_cast<Fn>(ar.at(va));
}

void r_atan2(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(float, float)>(0x14017d5e0);
    for (long i = 0; i < n; i++) {
        float x = g.val(-1000, 1000), y = g.val(-1000, 1000);
        if (!g.extremo) switch (g.um_em(8)) {
            case 0: x = g.uniforme(-3e-6f, 3e-6f); break;           // |x| threshold
            case 1: y = x * (g.um_em(2) ? 1.0f : -1.0f); break;     // |y/x| = 1
            case 2: y = g.uniforme(-3e-6f, 3e-6f); break;
            case 3: x = g.uniforme(-1, 1); y = g.uniforme(-1, 1); break;
        }
        Res r;
        r.um(o(y, x), d3priv::atan2_0_2pi(y, x));
        st.soma(r);
    }
}

void r_normaliza(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(float)>(0x14018c760);
    for (long i = 0; i < n; i++) {
        const float a = g.angulo();
        Res r;
        r.um(o(a), d3priv::angulo_normaliza_0_2pi(a));
        st.soma(r);
    }
}

void r_diferenca(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(float, float)>(0x1404e3f60);
    for (long i = 0; i < n; i++) {
        const float a = g.angulo(), b = g.angulo();
        Res r;
        r.um(o(a, b), d3priv::angulo_diferenca(a, b));
        st.soma(r);
    }
}

void r_aproxima(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(std::int64_t, float, float, float)>(0x1405ac9e0);
    for (long i = 0; i < n; i++) {
        const auto ig = static_cast<std::int64_t>(g.g());
        const float a = g.val(-100, 100);
        float b = g.val(-100, 100);
        const float p = g.val(-5, 50);
        if (!g.extremo && g.um_em(8) == 0) b = a;
        Res r;
        r.um(o(ig, a, b, p), d3priv::aproxima_valor(ig, a, b, p));
        st.soma(r);
    }
}

void r_raiz(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(float, float, float)>(0x1407e5ad0);
    for (long i = 0; i < n; i++) {
        const float a = g.val(-100, 100), b = g.val(-100, 100), c = g.val(-100, 100);
        Res r;
        r.um(o(a, b, c), d3priv::raiz_quadratica_tempo(a, b, c));
        st.soma(r);
    }
}

void r_quat_normaliza(Stats& st, long n, Rng& g) {
    auto o = orig<void(MS*)(float*)>(0x1405aefd0);
    for (long i = 0; i < n; i++) {
        Buf a;
        switch (g.um_em(4)) {
            case 0: g.unit(a.f, 4); break;
            case 1: g.vet(a.f, 4, -1e-20f, 1e-20f); break;
            default: g.vet(a.f, 4, -100, 100);
        }
        Buf b = a;
        o(a.f);
        d3priv::quat_normaliza(b.f);
        Res r;
        r.floats(a.f, b.f, 8);
        st.soma(r);
    }
}

void r_vec2(Stats& st, long n, Rng& g) {
    auto o = orig<float(MS*)(float*)>(0x1407e7c90);
    for (long i = 0; i < n; i++) {
        Buf a;
        if (g.um_em(4) == 0) g.vet(a.f, 2, -2e-6f, 2e-6f);  // 1e-6 threshold
        else g.vet(a.f, 2, -100, 100);
        Buf b = a;
        const float x = o(a.f), y = d3priv::vec2_normaliza(b.f);
        Res r;
        r.um(x, y);
        r.floats(a.f, b.f, 8);
        st.soma(r);
    }
}

void r_limita(Stats& st, long n, Rng& g) {
    auto o = orig<void(MS*)(float*)>(0x1407ebb60);
    for (long i = 0; i < n; i++) {
        Buf a;
        if (!g.extremo && g.um_em(2)) {  // norm close to 50
            g.unit(a.f, 3);
            const float s = g.uniforme(49.999f, 50.001f);
            for (int j = 0; j < 3; j++) a.f[j] *= s;
        } else {
            g.vet(a.f, 3, -100, 100);
        }
        Buf b = a;
        o(a.f);
        d3priv::vec3_limita_50(b.f);
        Res r;
        r.floats(a.f, b.f, 8);
        st.soma(r);
    }
}

void r_reflete(Stats& st, long n, Rng& g) {
    auto o = orig<float*(MS*)(std::int64_t, float*, const float*, const float*)>(0x1407e8530);
    for (long i = 0; i < n; i++) {
        const auto ig = static_cast<std::int64_t>(g.g());
        float v[3], nn[3];
        g.vet(v, 3, -100, 100);
        if (g.um_em(2)) g.unit(nn, 3);
        else g.vet(nn, 3, -3, 3);
        Buf a, b;
        float* pa = o(ig, a.f, v, nn);
        float* pb = d3priv::vec3_reflete(ig, b.f, v, nn);
        Res r;
        r.floats(a.f, b.f, 8);
        if (pa != a.f || pb != b.f) r.dif = true;
        st.soma(r);
    }
}

void r_quat_mul(Stats& st, long n, Rng& g) {
    auto o = orig<void(MS*)(const float*, float*, const float*)>(0x1403aa220);
    for (long i = 0; i < n; i++) {
        float p[4], q[4];
        if (g.um_em(4)) { g.unit(p, 4); g.unit(q, 4); }
        else { g.vet(p, 4, -100, 100); g.vet(q, 4, -100, 100); }
        Buf a, b;
        o(p, a.f, q);
        d3priv::quat_mul(p, b.f, q);
        Res r;
        r.floats(a.f, b.f, 8);
        st.soma(r);
    }
}

void r_rotaciona(Stats& st, long n, Rng& g) {
    auto o = orig<float*(MS*)(const float*, float*, const float*)>(0x14018c7b0);
    for (long i = 0; i < n; i++) {
        float q[4], v[3];
        if (g.um_em(4)) g.unit(q, 4);
        else g.vet(q, 4, -10, 10);
        g.vet(v, 3, -1000, 1000);
        Buf a, b;
        float* pa = o(q, a.f, v);
        float* pb = d3priv::quat_rotaciona_vec3(q, b.f, v);
        Res r;
        r.floats(a.f, b.f, 8);
        if (pa != a.f || pb != b.f) r.dif = true;
        st.soma(r);
    }
}

// Quaternion pair: independent, nearly equal or nearly opposite.
void par_quat(Rng& g, float* p, float* q) {
    g.unit(p, 4);
    g.unit(q, 4);
    if (g.extremo) return;
    const unsigned modo = g.um_em(4);
    if (modo < 2) return;
    const float s = modo == 2 ? 1.0f : -1.0f;
    for (int j = 0; j < 4; j++) q[j] = s * p[j] + g.uniforme(-1e-4f, 1e-4f);
}

void r_velocidade(Stats& st, long n, Rng& g) {
    auto o = orig<float*(MS*)(float*, const float*, const float*, float)>(0x1405ad180);
    for (long i = 0; i < n; i++) {
        float p[4], q[4];
        par_quat(g, p, q);
        const float k = g.val(-120, 120);
        Buf a, b;
        float* pa = o(a.f, p, q, k);
        float* pb = d3priv::quat_velocidade_angular(b.f, p, q, k);
        Res r;
        r.floats(a.f, b.f, 8);
        if (pa != a.f || pb != b.f) r.dif = true;
        st.soma(r);
    }
}

void r_interpola(Stats& st, long n, Rng& g) {
    auto o = orig<void(MS*)(const float*, const float*, float, float*)>(0x14018b8f0);
    for (long i = 0; i < n; i++) {
        float p[4], q[4];
        par_quat(g, p, q);
        const float t = g.val(0, 1);
        Buf a, b;
        o(p, q, t, a.f);
        d3priv::quat_interpola_curto(p, q, t, b.f);
        Res r;
        r.floats(a.f, b.f, 8);
        st.soma(r);
    }
}

struct VecId {
    float v[3];
    std::int32_t id;
};

long g_iguais = 0;  // coverage of both returns

void r_vec_id(Stats& st, long n, Rng& g) {
    auto o = orig<int(MS*)(const VecId*, const VecId*)>(0x140834da0);
    for (long i = 0; i < n; i++) {
        VecId a, b;
        g.vet(a.v, 3, -100, 100);
        a.id = static_cast<std::int32_t>(g.um_em(4));
        b = a;
        const unsigned j = g.um_em(3);
        switch (g.um_em(8)) {
            case 0: break;                                                  // equal
            case 1: b.v[j] = std::nextafter(b.v[j], INFINITY); break;       // 1 ulp
            case 2: b.v[j] = g.especial(); break;                           // NaN/extreme in b
            case 3: a.v[j] = g.especial(); break;                           // same in a
            case 4: b.id = a.id ^ (1 << g.um_em(32)); break;                // only the id
            case 5: a.v[j] = 0.0f; b.v[j] = -0.0f; break;                   // +0 == -0
            case 6: a.v[j] = b.v[j] = std::nanf(""); break;                 // NaN in both
            default: g.vet(b.v, 3, -100, 100); b.id = static_cast<std::int32_t>(g.um_em(4));
        }
        const int x = o(&a, &b), y = d3priv::vec3_id_igual(&a, &b);
        Res r;
        r.dif = x != y;
        g_iguais += x != 0;
        st.soma(r);
    }
}

struct Caso {
    const char* nome;
    void (*roda)(Stats&, long, Rng&);
};

const Caso CASOS[] = {
    {"atan2_0_2pi", r_atan2},
    {"angulo_normaliza_0_2pi", r_normaliza},
    {"angulo_diferenca", r_diferenca},
    {"aproxima_valor", r_aproxima},
    {"raiz_quadratica_tempo", r_raiz},
    {"quat_normaliza", r_quat_normaliza},
    {"vec2_normaliza", r_vec2},
    {"vec3_limita_50", r_limita},
    {"vec3_reflete", r_reflete},
    {"quat_mul", r_quat_mul},
    {"quat_rotaciona_vec3", r_rotaciona},
    {"quat_velocidade_angular", r_velocidade},
    {"quat_interpola_curto", r_interpola},
    {"vec3_id_igual", r_vec_id},
};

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
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", exe);
        return 2;
    }

    Stats total;
    for (const Caso& c : CASOS) {
        Stats st;
        Rng rng(seed);  // per function: reproduces on its own
        c.roda(st, N, rng);
        rng.extremo = true;
        c.roda(st, N / 2, rng);
        std::printf("%s: %ld casos (%ld extremos), %ld diferencas, %ld so no conteudo do NaN\n",
                    c.nome, st.casos, st.casos - N, st.difs, st.nan_only);
        total.casos += st.casos;
        total.difs += st.difs;
        total.nan_only += st.nan_only;
    }
    std::printf("vec3_id_igual: %ld casos com retorno 1\n", g_iguais);
    std::printf("TOTAL (seed %llu): %ld casos, %ld diferencas, %ld so no conteudo do NaN\n",
                static_cast<unsigned long long>(seed), total.casos, total.difs, total.nan_only);
    return total.difs ? 1 : 0;
}
