// F4A runner — TIER A float (escalar, SEM arg-ponteiro). Molde arena só p/ mmap+Rng.
// Auto-contido: edite SÓ este arquivo + docs/data/f4a-float.csv.
//
// TIER A = função escalar (float in, float out), sem ponteiro. Chame a original
// com args sorteados (padrão de bits completo p/ cobrir o domínio) e compare o
// retorno bit a bit (int = estrito). Reimplemente PORTÁVEL em C++.
// Regras (docs/f4-layout.md): PROIBIDO chamar a original / inline asm / truque;
// ordem das operações = ordem do disasm.
// Disasm (exe r-------- do d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   uso: f4a_float_runner <exe> [N]
#include <immintrin.h>

#include "f4b_arena.hpp"

using namespace f4b;

namespace {

long g_dif = 0;

u32 bits(float x) { u32 u; std::memcpy(&u, &x, 4); return u; }
bool ig_f(float a, float b) { return bits(a) == bits(b) || (std::isnan(a) && std::isnan(b)); }

void fecha(const char* nome, long casos, long difs) {
    std::printf("%-22s casos=%ld difs=%ld %s\n", nome, casos, difs, difs ? "FALHOU" : "OK");
    g_dif += difs;
}

// Entrada float: especiais/bits crus, faixa larga, faixa curta e inteiros+meio.
float amostra(Rng& r) {
    switch (r.g() % 6) {
        case 0: return r.especial();
        case 1: return r.uni(-4.0f, 4.0f);
        case 2: return r.uni(-200.0f, 200.0f);
        case 3: return static_cast<float>(static_cast<int>(r.g() % 41) - 20) * 0.5f;
        case 4: return r.uni(-1.7e7f, 1.7e7f);
        default: return r.uni(-2.0e-6f, 2.0e-6f);
    }
}

// ---- reimpls portáveis (ordem das operações = disasm) ----

// minss/maxss: devolvem o 2o operando se não-ordenado ou igual.
float minss(float a, float b) { return a < b ? a : b; }
float maxss(float a, float b) { return a > b ? a : b; }

// 0x14018acb0 : determinante 3x3.
float det3(float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8,
           float a9) {
    float t = a1 * a5 * a9;
    t -= a1 * a6 * a8;
    t += a2 * a6 * a7;
    t -= a2 * a4 * a9;
    t += a3 * a4 * a8;
    t -= a3 * a5 * a7;
    return t;
}

// 0x1401c47f0 : piso para inteiro.
int floor_to_int(float x) {
    int i = _mm_cvtt_ss2si(_mm_set_ss(x));
    if (!(x >= 0.0f)) i = static_cast<int>(static_cast<u32>(i) - 1u);
    return i;
}

// 0x1401c4820 : arredonda p/ inteiro mais próximo.
int round_to_int(float x) {
    if (!(std::fabs(x) > 8388607.0f)) {
        if (x > 0.0f) return static_cast<int>(bits(x + 8388608.0f) & 0x7fffff);
        if (x >= 0.0f) return 0;
        return -static_cast<int>(bits(x + -8388608.0f) & 0x7fffff);
    }
    if (x >= 0.0f) return floor_to_int(x + 0.5f);
    const double d = static_cast<double>(x - 0.5f);
    long long t = _mm_cvttsd_si64(_mm_set_sd(d));
    double v = d;
    if (t != INT64_MIN && static_cast<double>(t) != d) {
        t += std::signbit(d) ? 0 : 1;  // ceil
        v = static_cast<double>(t);
    }
    return _mm_cvttsd_si32(_mm_set_sd(v));
}

// 0x1403d0d70 : resto positivo.
float fmod_pos(float x, float y) {
    const int t = _mm_cvtt_ss2si(_mm_set_ss(x / y));
    float r = x - static_cast<float>(t) * y;
    if (!(r >= 0.0f)) r += y;
    return r;
}

// 0x1404d2b60 : raiz máxima da quadrática.
float quad_max_root(float a, float b, float c, float d, float e) {
    const float ba = b / a;
    if (!(e >= 1e-6f)) return (ba - c) / d;
    const float e4 = e * 4.0f;
    const float disc = d * d - (c - ba) * e4;
    if (!(disc > 0.0f)) return 0.0f;
    const float s = std::sqrt(disc);
    const float he = 0.5f / e;
    const float r1 = (s - d) * he;
    const float r2 = (-s - d) * he;
    return maxss(r2, r1);
}

constexpr float kPi = 3.14159274f;       // 0x40490fdb
constexpr float k2Pi = 6.28318548f;      // 0x40c90fdb
constexpr float k16Pi = 50.2654839f;     // 0x42490fdb
constexpr float kEps = 1e-6f;            // 0x358637bd

// normalização de ângulo inline (usada 2x no 0x140589b10).
float wrap_2pi(float x) {
    float y;
    bool sobe;
    if (!(x >= -k16Pi)) {
        y = -k16Pi;
        sobe = true;
    } else {
        y = minss(x, k16Pi);
        sobe = !(y >= 0.0f);
    }
    if (sobe) {
        do {
            y += k2Pi;
        } while (!(y >= 0.0f));
    }
    while (y > k2Pi) y += -k2Pi;
    return y;
}

// núcleo comum 0x140589b10 / 0x140589d20: freio/aceleração de velocidade.
// d = erro (!=0), v = velocidade; devolve o passo atualizado.
float passo_vel(float v, float d, float e, float c, float acel) {
    if (v > 0.0f && d < 0.0f) v = 0.0f;
    if (!(v >= 0.0f) && d > 0.0f) v = 0.0f;
    const float s = d >= 0.0f ? 1.0f : -1.0f;
    const float q = (v * v) / std::fabs(d + d);
    if (std::fabs(q) > e) {
        v -= q * s;
    } else if (!(std::fabs(v) > c)) {
        v = s * acel + v;
    }
    return v;
}

float limita(float v, float c) {
    float x = -c;
    if (v >= x) x = minss(v, c);
    return x;
}

// 0x140589b10 : (vel, atual, max, acel, freio, alvo, out*) com ângulos.
void aproxima_ang(float a, float b, float c, float d, float e, float f, float* out) {
    float dif = wrap_2pi(f - b);
    if (dif > kPi) dif -= k2Pi;
    if (!(std::fabs(dif) >= kEps)) {
        *out = b;
        return;
    }
    const float v = passo_vel(a, dif, e, c, d);
    if (!(std::fabs(dif) > std::fabs(v))) {
        *out = f;
        return;
    }
    *out = wrap_2pi(limita(v, c) + b);
}

// 0x140589d20 : versão linear (sem escrever out se |alvo-atual| < eps).
void aproxima_lin(float a, float b, float c, float d, float e, float f, float* out) {
    const float dif = f - b;
    if (!(std::fabs(dif) >= kEps)) return;
    const float v = passo_vel(a, dif, e, c, d);
    if (!(std::fabs(dif) > std::fabs(v))) {
        *out = f;
        return;
    }
    *out = limita(v, c) + b;
}

void soma_sat(u8* p, const u8* cor) {
    for (int k = 0; k < 3; k++) {
        const unsigned s = static_cast<unsigned>(p[k]) + cor[0xc + k];
        p[k] = static_cast<u8>(s < 255 ? s : 255);
    }
}
void poe1(u8* p) {
    const u32 um = 1;
    std::memcpy(p, &um, 4);
}

// 0x1405d4f30 : (grade*, t, cor*) 6 linhas x 22 colunas.
void grade_coluna(u8* g, float t, const u8* cor) {
    float x3 = t - 0.5f;
    const float x5 = 0.5f - t;
    x3 = maxss(x3, 0.0f);
    for (u32 i = 0; i < 22; i++) {
        const float x = static_cast<float>(i) * 0.0476190485f;
        bool faz = x > x5 && !(x >= 0.5f - x3);
        if (!faz) faz = x > x3 + 0.5f && !(x >= t + 0.5f);
        if (!faz) continue;
        for (int l = 0; l < 6; l++) {
            soma_sat(g + l * 0x58 + i * 4, cor);
            poe1(g + 0x210 + l * 0x58 + i * 4);
        }
    }
}

// 0x1405d5290 : (grade*, t, cor*) preenche linhas inteiras.
void grade_linha(u8* g, float t, const u8* cor) {
    const float x2 = t + t;
    const float x3 = maxss(x2 - 1.0f, 0.0f);
    for (u32 l = 0; l < 6; l++) {
        const float x = 1.0f - static_cast<float>(l) * 0.2f;
        if (!(x >= x3)) continue;
        if (x >= x2) continue;
        for (u32 j = 0; j < 22; j++) {
            const u32 el = l * 22 + j;
            soma_sat(g + el * 4, cor);
            poe1(g + ((l + 6) * 22 + j) * 4);
        }
    }
}

constexpr float kS16 = 3.0517578125e-05f;      // 2^-15
constexpr float kFrac = 2.3283064365386963e-10f;  // 2^-32

float s16(const std::int16_t* s, u32 i) { return static_cast<float>(s[i]); }

// 0x140d44c80 : resample estéreo linear (posição 32.32).
void resample_lin(float* out, int n, const std::int16_t* src, u64* pos, const u64* passo) {
    auto um = [&](float* o) {
        const u64 p = *pos;
        const float f = static_cast<float>(static_cast<u32>(p)) * kFrac;
        const float g = 1.0f - f;
        const u32 i = static_cast<u32>(p >> 32) * 2u;
        const float l = s16(src, i + 2) * kS16 * f + s16(src, i) * kS16 * g;
        const float r = s16(src, i + 3) * kS16 * f + s16(src, i + 1) * kS16 * g;
        o[0] = l;
        o[1] = r;
    };
    for (int q = n >> 2; q != 0; q--) {
        float t[8];
        for (int k = 0; k < 4; k++) {
            um(t + 2 * k);
            *pos += *passo;
        }
        std::memcpy(out, t, sizeof t);
        out += 8;
    }
    for (int k = n & 3; k != 0; k--) {
        um(out);
        out += 2;
        *pos += *passo;
    }
}

// 0x140d4de50 : resample estéreo sem interpolação.
void resample_prox(float* out, int n, const std::int16_t* src, u64* pos, const u64* passo) {
    auto um = [&](float* o) {
        const u32 i = static_cast<u32>(*pos >> 32) * 2u;
        o[0] = s16(src, i) * kS16;
        o[1] = s16(src, i + 1) * kS16;
    };
    for (int q = n >> 2; q != 0; q--) {
        float t[8];
        for (int k = 0; k < 4; k++) {
            um(t + 2 * k);
            *pos += *passo;
        }
        std::memcpy(out, t, sizeof t);
        out += 8;
    }
    for (int k = n & 3; k != 0; k--) {
        um(out);
        out += 2;
        *pos += *passo;
    }
}

// 0x140d5f180 / 0x140d69850 / 0x140ddc700 : render_line do floor1 (Vorbis).
// tab = tabela const de 256 floats (.rdata de cada cópia).
void linha_floor(const float* tab, int n, int x0, int x1, int y0, int y1, float* d) {
    const int dy = y1 - y0;
    const int adx = x1 - x0;
    const int base = dy / adx;
    const int sy = base + (dy < 0 ? -1 : 1);
    const int ady = std::abs(dy) - std::abs(base * adx);
    long long y = y0;
    const int fim = n <= x1 ? n : x1;
    int err = 0;
    if (x0 < fim) d[x0] = tab[y] * d[x0];
    for (long long x = static_cast<long long>(x0) + 1; x < fim; x++) {
        err += ady;
        if (err >= adx) {
            err -= adx;
            y += sy;
        } else {
            y += base;
        }
        d[x] = tab[y] * d[x];
    }
}

// ---- comparação ----

constexpr int kG = 0x800;  // buffer das funções com ponteiro

// setup preenche o buffer; o/nv operam sobre ele. estrito=false tolera NaN==NaN por palavra.
template <class Setup, class O, class Nv>
void buf_caso(const char* nome, long N, u64 seed, bool estrito, Setup setup, O o, Nv nv) {
    Rng r(seed);
    alignas(16) static u8 base[kG], mo[kG], mn[kG];
    long dif = 0;
    for (long i = 0; i < N; i++) {
        for (int k = 0; k < kG; k += 8) {
            const u64 v = r.g();
            std::memcpy(base + k, &v, 8);
        }
        auto a = setup(r, base);
        std::memcpy(mo, base, kG);
        std::memcpy(mn, base, kG);
        o(mo, a);
        nv(mn, a);
        if (std::memcmp(mo, mn, kG) == 0) continue;
        bool d = estrito;
        for (int k = 0; k < kG && !d; k += 4) {
            float x, y;
            std::memcpy(&x, mo + k, 4);
            std::memcpy(&y, mn + k, 4);
            d = !ig_f(x, y);
        }
        if (d) dif++;
    }
    fecha(nome, N, dif);
}

struct Angulo { float a, b, c, d, e, f; };
struct Grade { float t; };
struct Res { int n; };
struct Lin { int n, x0, x1, y0, y1; };

void testa_aprox(const char* nome, long N, u64 seed, u64 va,
                 void (*nv)(float, float, float, float, float, float, float*)) {
    using Fn = void(MS*)(float, float, float, float, float, float, float*);
    auto o = reinterpret_cast<Fn>(ar.at(va));
    buf_caso(
        nome, N, seed, false,
        [](Rng& r, u8*) {
            Angulo a{amostra(r), amostra(r), amostra(r), amostra(r), amostra(r), amostra(r)};
            if (r.g() % 8 == 0) a.f = a.b + r.uni(-2e-6f, 2e-6f);
            if (r.g() % 2) a.c = std::fabs(a.c);
            return a;
        },
        [&](u8* m, const Angulo& a) {
            o(a.a, a.b, a.c, a.d, a.e, a.f, reinterpret_cast<float*>(m));
        },
        [&](u8* m, const Angulo& a) {
            nv(a.a, a.b, a.c, a.d, a.e, a.f, reinterpret_cast<float*>(m));
        });
}

void testa_grade(const char* nome, long N, u64 seed, u64 va, void (*nv)(u8*, float, const u8*)) {
    // rcx=grade, xmm1=t, r8=cor
    using Fn = void(MS*)(u8*, float, const u8*);
    auto o = reinterpret_cast<Fn>(ar.at(va));
    buf_caso(
        nome, N, seed, true,
        [](Rng& r, u8*) {
            Grade g{(r.g() % 3) ? r.uni(-0.6f, 1.6f) : amostra(r)};
            return g;
        },
        [&](u8* m, const Grade& g) { o(m, g.t, m + 0x600); },
        [&](u8* m, const Grade& g) { nv(m, g.t, m + 0x600); });
}

// layout do buffer: out@0 (<=96B), src int16@0x100 (0x600B), pos@0x700, passo@0x708.
void testa_res(const char* nome, long N, u64 seed, u64 va,
               void (*nv)(float*, int, const std::int16_t*, u64*, const u64*)) {
    using Fn = void(MS*)(float*, int, const std::int16_t*, u64*, const u64*);
    auto o = reinterpret_cast<Fn>(ar.at(va));
    auto chama = [](auto fn, u8* m, int n) {
        fn(reinterpret_cast<float*>(m), n, reinterpret_cast<const std::int16_t*>(m + 0x100),
           reinterpret_cast<u64*>(m + 0x700), reinterpret_cast<const u64*>(m + 0x708));
    };
    buf_caso(
        nome, N, seed, true,
        [](Rng& r, u8* b) {
            const u64 pos = (static_cast<u64>(r.g() % 64) << 32) | r.w();
            const u64 passo = r.g() % (16ull << 32);
            std::memcpy(b + 0x700, &pos, 8);
            std::memcpy(b + 0x708, &passo, 8);
            return Res{static_cast<int>(r.g() % 13)};
        },
        [&](u8* m, const Res& a) { chama(o, m, a.n); },
        [&](u8* m, const Res& a) { chama(nv, m, a.n); });
}

void testa_floor(const char* nome, long N, u64 seed, u64 va, u64 tabva) {
    using Fn = void(MS*)(int, int, int, int, int, float*);
    auto o = reinterpret_cast<Fn>(ar.at(va));
    const float* tab = reinterpret_cast<const float*>(ar.at(tabva));
    buf_caso(
        nome, N, seed, false,
        [](Rng& r, u8* b) {
            for (int k = 0; k < kG; k += 4) {
                const float v = (r.g() % 8) ? r.uni(-100.0f, 100.0f) : r.especial();
                std::memcpy(b + k, &v, 4);
            }
            Lin a;
            a.x0 = static_cast<int>(r.g() % 200);
            a.x1 = a.x0 + 1 + static_cast<int>(r.g() % ((r.g() & 1) ? 8 : 250));
            a.n = static_cast<int>(r.g() % 500);
            a.y0 = static_cast<int>(r.g() % 256);
            a.y1 = static_cast<int>(r.g() % 256);
            return a;
        },
        [&](u8* m, const Lin& a) {
            o(a.n, a.x0, a.x1, a.y0, a.y1, reinterpret_cast<float*>(m));
        },
        [&](u8* m, const Lin& a) {
            linha_floor(tab, a.n, a.x0, a.x1, a.y0, a.y1, reinterpret_cast<float*>(m));
        });
}

void run(long N, u64 seed) {
    {  // 0x14018acb0
        using Fn = float(MS*)(float, float, float, float, float, float, float, float, float);
        auto o = reinterpret_cast<Fn>(ar.at(0x14018acb0));
        Rng r(seed);
        long dif = 0;
        for (long i = 0; i < N; i++) {
            float a[9];
            for (float& x : a) x = amostra(r);
            if (!ig_f(o(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]),
                      det3(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8])))
                dif++;
        }
        fecha("det3", N, dif);
    }
    auto f_i = [&](const char* nome, u64 va, int (*nv)(float)) {
        auto o = reinterpret_cast<int(MS*)(float)>(ar.at(va));
        Rng r(seed);
        long dif = 0;
        for (long i = 0; i < N; i++) {
            float x = amostra(r);
            if (r.g() % 4 == 0) {
                const u32 u = r.w();
                std::memcpy(&x, &u, 4);
            }
            if (o(x) != nv(x)) dif++;
        }
        fecha(nome, N, dif);
    };
    f_i("floor_to_int", 0x1401c47f0, floor_to_int);
    f_i("round_to_int", 0x1401c4820, round_to_int);
    {  // 0x1403d0d70
        auto o = reinterpret_cast<float(MS*)(float, float)>(ar.at(0x1403d0d70));
        Rng r(seed);
        long dif = 0;
        for (long i = 0; i < N; i++) {
            const float x = amostra(r), y = amostra(r);
            if (!ig_f(o(x, y), fmod_pos(x, y))) dif++;
        }
        fecha("fmod_pos", N, dif);
    }
    {  // 0x1404d2b60
        using Fn = float(MS*)(float, float, float, float, float);
        auto o = reinterpret_cast<Fn>(ar.at(0x1404d2b60));
        Rng r(seed);
        long dif = 0;
        for (long i = 0; i < N; i++) {
            float a[5];
            for (float& x : a) x = amostra(r);
            if (!ig_f(o(a[0], a[1], a[2], a[3], a[4]),
                      quad_max_root(a[0], a[1], a[2], a[3], a[4])))
                dif++;
        }
        fecha("quad_max_root", N, dif);
    }
    testa_aprox("aproxima_ang", N, seed, 0x140589b10, aproxima_ang);
    testa_aprox("aproxima_lin", N, seed, 0x140589d20, aproxima_lin);
    testa_grade("grade_coluna", N, seed, 0x1405d4f30, grade_coluna);
    testa_grade("grade_linha", N, seed, 0x1405d5290, grade_linha);
    testa_res("resample_lin", N, seed, 0x140d44c80, resample_lin);
    testa_res("resample_prox", N, seed, 0x140d4de50, resample_prox);
    testa_floor("floor1_line_a", N, seed, 0x140d5f180, 0x1411bdb20);
    testa_floor("floor1_line_b", N, seed, 0x140d69850, 0x1411be080);
    testa_floor("floor1_line_c", N, seed, 0x140ddc700, 0x1411fd640);
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 400000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4A float: total difs=%ld ===\n", g_dif);
    return g_dif == 0 ? 0 : 1;
}
