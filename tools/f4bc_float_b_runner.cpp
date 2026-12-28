// F4BC runner — TIER B ENCADEADO float, frente B. Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-float-b.csv.
//
// ENCADEADO = a função faz deref de um ponteiro CARREGADO de uma base que NÃO é
// o próprio arg (ex.: p = [rcx+0x10]; usa [p+0x8]). Para validar na arena, no
// lambda `setup` escreva um ponteiro VÁLIDO dentro da arena no offset de onde a
// função carrega, p/ o deref cair numa região mapeada. Ex.:
//   roda("nome", N, seed,
//        [](Rng& r, char* m){ wq(m, R0+0x10, end_de(m+R1)); /* [obj+0x10] -> R1 */
//                             preenche_aleatorio(r, m+R1, 0x80); },
//        [&](char* m){ o(m+R0); return fecha(m); },
//        [&](char* m){ nossa(m+R0); return fecha(m); });
// Regras (docs/f4-layout.md): PROIBIDO chamar a original / inline asm / truque;
// ordem FP = ordem do disasm; int = comparação estrita (hash do buffer).
// Normalize ponteiros p/ dentro do buffer via fecha()/norm_self (ver f4b_int_a_runner).
// Disasm (exe r-------- do d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   uso: f4bc_float_b_runner <exe> [N]
#include <immintrin.h>

#include <algorithm>
#include <bit>

#include "f4b_arena.hpp"

using namespace f4b;

namespace {

using V1 = void(MS*)(void*);
using V1R = void*(MS*)(void*);
using V2 = void(MS*)(void*, void*);
using VI1 = int(MS*)(void*);

inline void wq(char* p, int off, u64 v) { std::memcpy(p + off, &v, 8); }
inline u64 rq(const char* p, int off) { u64 v; std::memcpy(&v, p + off, 8); return v; }
inline u64 end_de(const void* p) { return reinterpret_cast<u64>(p); }

u64 estrito(const char* m, u64 ret) {
    u64 h = 0xcbf29ce484222325ull ^ ret;
    h *= 0x100000001b3ull;
    for (int i = 0; i < kBuf; i++) h = (h ^ static_cast<u8>(m[i])) * 0x100000001b3ull;
    return h;
}
void norm_self(char* m) {
    const u64 b = end_de(m);
    for (int k = 0; k < kBuf; k += 8) {
        const u64 v = rq(m, k);
        if (v >= b && v < b + kBuf) wq(m, k, v - b);
    }
}
u64 fecha(char* m, const void* ret = nullptr) {
    const u64 b = end_de(m), r = end_de(ret);
    norm_self(m);
    return estrito(m, (r >= b && r < b + kBuf) ? r - b : r);
}

// ---- arena grande local ----
// roda() do header tem buffer fixo de 512 B e roda o setup só no buffer-base
// (ponteiro armado apontaria p/ fora das cópias). Aqui: buffer de 4 KiB e o
// setup roda em CADA lado (mesmo estado de Rng), armando ponteiros próprios.
constexpr int kG = 4096;

// estrito=true: byte a byte (saída int16/ponteiro, onde "NaN" seria mascarar dif).
template <class Setup, class Orig, class Nossa>
void roda_g(const char* nome, long N, u64 seed, bool estr, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    alignas(16) static char base[kG], mo[kG], mn[kG];
    long casos = 0, difs = 0, nan_only = 0;
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kG; k += kBuf) preenche(rng, base + k);
        if (i & 1)  // metade "mansa": só floats finitos (valores, não só NaN/inf)
            for (int k = 0; k < kG; k += 4) {
                const float f = rng.uni(-4.0f, 4.0f);
                std::memcpy(base + k, &f, 4);
            }
        std::memcpy(mo, base, kG);
        std::memcpy(mn, base, kG);
        Rng r2 = rng;
        setup(rng, mo);
        setup(r2, mn);
        const u64 ro = o(mo), rn = nv(mn);
        for (char* m : {mo, mn}) {
            const u64 b = end_de(m);
            for (int k = 0; k < kG; k += 8) {
                const u64 v = rq(m, k);
                if (v >= b && v < b + kG) wq(m, k, v - b);
            }
        }
        casos++;
        bool dif = (ro != rn), nan = false;
        int onde = -1;
        if (std::memcmp(mo, mn, kG) != 0) {
            for (int k = 0; k < kG; k += 4) {
                if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
                float fo, fn;
                std::memcpy(&fo, mo + k, 4);
                std::memcpy(&fn, mn + k, 4);
                if (!estr && std::isnan(fo) && std::isnan(fn)) { nan = true; continue; }
                dif = true;
                if (onde < 0) onde = k;
            }
        }
        if (dif) {
            if (difs < 5)
                std::printf("  DIF %s caso=%ld ret=%llu/%llu off=0x%x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            difs++;
            g_total++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-16s casos=%ld difs=%ld nan_only=%ld %s\n", nome, casos, difs, nan_only,
                difs == 0 ? "OK" : "XX");
}

// constantes .rdata usadas pelas funções
const float k_frac = std::bit_cast<float>(u32{0x2f800000u});   // 0x140fd1b3c
const float k_min = std::bit_cast<float>(u32{0x7f7fffffu});     // 0x14104d194

// ---- helpers ----
inline float rf(const char* p, int off) { float v; std::memcpy(&v, p + off, 4); return v; }
inline void wf(char* p, int off, float v) { std::memcpy(p + off, &v, 4); }
inline u32 rd(const char* p, int off) { u32 v; std::memcpy(&v, p + off, 4); return v; }
inline void wd(char* p, int off, u32 v) { std::memcpy(p + off, &v, 4); }
inline short rs(const char* p, std::int64_t off) { short v; std::memcpy(&v, p + off, 2); return v; }
inline void ws(char* p, std::int64_t off, short v) { std::memcpy(p + off, &v, 2); }
inline char* rp(const char* p, int off) { return reinterpret_cast<char*>(rq(p, off)); }
inline void wp(char* p, int off, const void* v) { wq(p, off, end_de(v)); }
inline __m128 ld(const char* p) { return _mm_loadu_ps(reinterpret_cast<const float*>(p)); }
inline void st(char* p, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(p), v); }
inline __m128 k4(u32 a, u32 b, u32 c, u32 d) {
    return _mm_castsi128_ps(_mm_setr_epi32(static_cast<int>(a), static_cast<int>(b),
                                           static_cast<int>(c), static_cast<int>(d)));
}
inline __m128 k1(u32 a) { return k4(a, a, a, a); }
inline float fmul(float a, float b) { return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fadd(float a, float b) { return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fsub(float a, float b) { return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a), _mm_set_ss(b))); }
#define SPLAT(v, i) _mm_shuffle_ps((v), (v), (i) * 0x55)

// ---- reimpls portáveis ----

// 0x140f43f20: classifica *x (inf -> x*0, NaN -> x*x, finito -> nada).
int nv_f43f20(char* x, char* out) {
    const u32 v = rd(x, 0);
    if ((v & 0x7f800000u) != 0x7f800000u) return 0;
    if ((v & 0x7fffffffu) == 0x7f800000u) {
        wf(out, 0, fmul(rf(x, 0), 0.0f));
        return 1;
    }
    wf(out, 0, fmul(rf(x, 0), rf(x, 0)));
    return 0;
}

// 0x140ead850: ponto contra 6 planos (nx,ny,nz,d), do 5 ao 0.
int nv_ead850(const char* planos, const char* p) {
    const float z = rf(p, 8), x = rf(p, 0), y = rf(p, 4);
    for (int i = 5; i >= 0; i--) {
        const char* pl = planos + 16 * i;
        float a = fmul(x, rf(pl, 0));
        const float b = fmul(y, rf(pl, 4));
        float c = fmul(z, rf(pl, 8));
        a = fadd(a, b);
        c = fadd(c, rf(pl, 12));
        a = fadd(a, c);
        if (a > 0.0f) return 0;
    }
    return 1;
}

// 0x140eae620: esfera contra 6 planos.
int nv_eae620(const char* planos, const char* s) {
    const float raio = rf(s, 12), z = rf(s, 8), x = rf(s, 0), y = rf(s, 4);
    for (int i = 5; i >= 0; i--) {
        const char* pl = planos + 16 * i;
        float a = fmul(y, rf(pl, 4));
        const float b = fmul(x, rf(pl, 0));
        float c = fmul(z, rf(pl, 8));
        a = fadd(a, b);
        c = fadd(c, rf(pl, 12));
        a = fadd(a, c);
        if (a > raio) return 0;
    }
    return 1;
}

// 0x140eae4f0: AABB (centro, extensão) contra 6 planos.
int nv_eae4f0(const char* planos, const char* bx) {
    const float ex = rf(bx, 12), ey = rf(bx, 16), ez = rf(bx, 20);
    const float cx = rf(bx, 0), cy = rf(bx, 4), cz = rf(bx, 8);
    auto neg = [](float v) { return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(v), k1(0x80000000u))); };
    for (int i = 5; i >= 0; i--) {
        const char* pl = planos + 16 * i;
        float nx = rf(pl, 0);
        float t = ex;
        if (nx >= 0.0f) t = neg(t);
        float ny = rf(pl, 4);
        const float px = fadd(cx, t);
        t = ey;
        if (ny >= 0.0f) t = neg(t);
        const float nz = rf(pl, 8);
        const float py = fadd(cy, t);
        t = ez;
        if (nz >= 0.0f) t = neg(t);
        float s = fadd(cz, t);
        ny = fmul(ny, py);
        nx = fmul(nx, px);
        ny = fadd(ny, nx);
        s = fmul(s, nz);
        s = fadd(s, rf(pl, 12));
        s = fadd(s, ny);
        if (s > 0.0f) return 0;
    }
    return 1;
}

// 0x140eb52c0: spline Catmull-Rom (4 vec3, t).
void nv_eb52c0(const char* p0, const char* p1, const char* p2, const char* p3, float t, char* out) {
    const float t2 = fmul(t, t);
    float w2 = fadd(t2, t2);
    float w3 = fmul(t2, t);
    const float c5 = fmul(t2, 5.0f);
    float a = fmul(w3, 3.0f);
    float w0 = fsub(w2, w3);
    w3 = fsub(w3, t2);
    float w1 = a;
    a = fmul(a, 0.5f);
    w1 = fsub(w1, c5);
    w0 = fsub(w0, t);
    w3 = fmul(w3, 0.5f);
    w2 = fsub(w2, a);
    const float th = fmul(t, 0.5f);
    w1 = fmul(w1, 0.5f);
    w0 = fmul(w0, 0.5f);
    w2 = fadd(w2, th);
    w1 = fadd(w1, 1.0f);

    float y = fmul(w3, rf(p3, 4));
    float x = fmul(w0, rf(p0, 0));
    float u = fmul(w2, rf(p2, 0));
    float v = fmul(w1, rf(p1, 0));
    x = fadd(x, u);
    u = fmul(w3, rf(p3, 0));
    float z = fmul(w3, rf(p3, 8));
    v = fadd(v, u);
    u = fmul(w2, rf(p2, 4));
    const float z2 = fmul(w2, rf(p2, 8));
    x = fadd(x, v);
    float q = fmul(w1, rf(p1, 8));
    y = fadd(y, u);
    v = fmul(w1, rf(p1, 4));
    z = fadd(z, z2);
    const float z0 = fmul(w0, rf(p0, 8));
    u = fmul(w0, rf(p0, 4));
    q = fadd(q, z0);
    v = fadd(v, u);
    wf(out, 0, x);
    z = fadd(z, q);
    y = fadd(y, v);
    wf(out, 8, z);
    wf(out, 4, y);
}

// 0x140de0f30: transformação in-place de coeficientes (d[0..n]).
void nv_de0f30(char* d, int n) {
    wf(d, 0, fmul(rf(d, 0), 0.5f));
    for (int k = 2; k <= n; k++)
        for (int j = n; j >= k; j--) {
            const float v = rf(d, 4 * j);
            wf(d, 4 * j - 8, fsub(rf(d, 4 * j - 8), v));
            wf(d, 4 * j, fadd(v, v));
        }
}

// 0x140d4dd30: reamostragem mono int16->float, posição 32.32 em *pos.
void nv_d4dd30(char* out, int n, const char* tab, char* pos, const char* passo) {
    auto amostra = [&]() {
        const u32 idx = rd(pos, 4);
        const short s = rs(tab, static_cast<std::int64_t>(static_cast<u64>(idx) * 2));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
        return fmul(static_cast<float>(s), 3.0517578125e-05f);
    };
    int g = n >> 2;
    for (; g != 0; g--, out += 16) {
        const float a = amostra(), b = amostra(), c = amostra(), d = amostra();
        wf(out, 12, d);
        wf(out, 0, a);
        wf(out, 4, b);
        wf(out, 8, c);
    }
    for (int r = n & 3; r != 0; r--, out += 4) {
        const u32 idx = rd(pos, 4);
        const short s = rs(tab, static_cast<std::int64_t>(static_cast<u64>(idx) * 2));
        wf(out, 0, fmul(static_cast<float>(s), 3.0517578125e-05f));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140d463e0: idem, estéreo (pares SIMD + cauda).
void nv_d463e0(char* out, int n, const char* tab, char* pos, const char* passo) {
    const u64 p = rq(passo, 0);
    u64 l0 = rq(pos, 0), l1 = rq(pos, 0) + p;
    auto s = [&](std::int32_t i, int d) {
        return static_cast<float>(rs(tab, static_cast<std::int64_t>(i) * 2 + d));
    };
    int feito = 0;
    if (n - 1 > 0) {
        const u32 it = (static_cast<u32>(n - 2) >> 1) + 1;
        feito = static_cast<int>(it * 2);
        for (u32 k = 0; k < it; k++, out += 16) {
            const std::int32_t i0 = static_cast<std::int32_t>(static_cast<u32>(l0 >> 32) * 2u);
            const std::int32_t i1 = static_cast<std::int32_t>(static_cast<u32>(l1 >> 32) * 2u);
            l0 += p * 2;
            l1 += p * 2;
            const __m128 v = _mm_setr_ps(s(i0, 0), s(i0, 2), s(i1, 0), s(i1, 2));
            st(out, _mm_mul_ps(v, k1(0x38000000u)));
        }
    }
    wq(pos, 0, l0);
    for (int r = n - feito; r != 0; r--) {
        const u32 i = rd(pos, 4) * 2u;
        out += 8;
        const short a = rs(tab, static_cast<std::int64_t>(static_cast<u64>(i) * 2));
        const short b = rs(tab, static_cast<std::int64_t>(static_cast<u64>(i + 1) * 2));
        wf(out, -8, fmul(static_cast<float>(a), 3.0517578125e-05f));
        wf(out, -4, fmul(static_cast<float>(b), 3.0517578125e-05f));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140d4d640: mono -> 8 canais, ganho por canal em coef[k*0x80]; acumula se flag==0.
void nv_d4d640(const char* in, char* out, u32 n, const char* coef, int flag) {
    float g[8];
    for (int c = 0; c < 8; c++) g[c] = rf(coef, c * 0x80);
    for (u32 i = 0; i < n; i++) {
        const float x = rf(in, static_cast<int>(i) * 4);
        for (int c = 0; c < 8; c++) {
            const int o = static_cast<int>(i) * 32 + c * 4;
            float v = fmul(x, g[c]);
            if (flag == 0) v = fadd(v, rf(out, o));
            wf(out, o, v);
        }
    }
}

// 0x140d4d750: ganho único sobre n floats; acumula se flag==0.
void nv_d4d750(const char* in, char* out, int n, const char* coef, int flag) {
    const float g = rf(coef, 0);
    for (int i = 0; i < n; i++) {
        float v = fmul(rf(in, 4 * i), g);
        if (flag == 0) v = fadd(v, rf(out, 4 * i));
        wf(out, 4 * i, v);
    }
}

// 0x140d4da20: ganho estéreo (coef[0], coef[0x84]) sobre n frames.
void nv_d4da20(const char* in, char* out, int n, const char* coef, int flag) {
    const float g[2] = {rf(coef, 0), rf(coef, 0x84)};
    for (int i = 0; i < 2 * n; i++) {
        float v = fmul(rf(in, 4 * i), g[i & 1]);
        if (flag == 0) v = fadd(v, rf(out, 4 * i));
        wf(out, 4 * i, v);
    }
}

// 0x140d4d850: estéreo -> 8 canais (matriz 2x8).
void nv_d4d850(const char* in, char* out, u32 n, const char* coef, int flag) {
    float a[8], b[8];
    for (int c = 0; c < 8; c++) {
        a[c] = rf(coef, c * 0x80);
        b[c] = rf(coef, c * 0x80 + 4);
    }
    for (u32 i = 0; i < n; i++) {
        const float x0 = rf(in, static_cast<int>(i) * 8), x1 = rf(in, static_cast<int>(i) * 8 + 4);
        for (int c = 0; c < 8; c++) {
            const int o = static_cast<int>(i) * 32 + c * 4;
            float v;
            if (flag != 0) {
                const float q = fmul(x1, b[c]);
                v = fadd(q, fmul(x0, a[c]));
            } else {
                const float s = fadd(fmul(x0, a[c]), rf(out, o));
                v = fadd(s, fmul(x1, b[c]));
            }
            wf(out, o, v);
        }
    }
}

// 0x140d4d440: 8 canais -> 8 canais (matriz 8x8 via vdpps por metade de 128b).
void nv_d4d440(const char* in, char* out, u32 n, const char* coef, int flag) {
    __m128 m[8][2];
    for (int k = 0; k < 8; k++) {
        m[k][0] = ld(coef + k * 0x80);
        m[k][1] = ld(coef + k * 0x80 + 16);
    }
    for (u32 i = 0; i < n; i++) {
        const int off = static_cast<int>(i) * 32;
        __m128 a[2], b[2];  // a = linhas pares (0,2,4,6), b = ímpares; [metade]
        for (int h = 0; h < 2; h++) {
            const __m128 x = ld(in + off + 16 * h);
            auto dp = [&](int lin) {
                const __m128 p = _mm_mul_ps(x, m[lin][h]);
                const float l = fadd(_mm_cvtss_f32(p), _mm_cvtss_f32(SPLAT(p, 1)));
                const float r = fadd(_mm_cvtss_f32(SPLAT(p, 2)), _mm_cvtss_f32(SPLAT(p, 3)));
                return fadd(l, r);
            };
            a[h] = _mm_setr_ps(dp(0), dp(2), dp(4), dp(6));
            b[h] = _mm_setr_ps(dp(1), dp(3), dp(5), dp(7));
        }
        __m128 lo = _mm_add_ps(_mm_unpacklo_ps(a[1], b[1]), _mm_unpacklo_ps(a[0], b[0]));
        __m128 hi = _mm_add_ps(_mm_unpackhi_ps(a[1], b[1]), _mm_unpackhi_ps(a[0], b[0]));
        if (flag == 0) {
            hi = _mm_add_ps(hi, ld(out + off + 16));
            lo = _mm_add_ps(lo, ld(out + off));
        }
        st(out + off, lo);
        st(out + off + 16, hi);
    }
}

// 0x140d4b660 / 0x140d4b9a0: downmix de 8 canais (transposição + soma ponderada).
void nv_d4b660(const char* in, char* saida, u32 n) {
    n >>= 2;
    if (n == 0) return;
    char* out = rp(saida, 0);
    for (u32 i = 0; i < n; i++) {
        const char* s = in + 128 * static_cast<std::size_t>(i);
        __m128 x11 = ld(s), x7 = x11, x10 = ld(s + 16), x3 = ld(s + 32), x5 = x10;
        x11 = _mm_unpackhi_ps(x11, x3);
        const __m128 x1a = ld(s + 48);
        __m128 x4 = ld(s + 64), x9 = ld(s + 80), x6 = x4;
        x6 = _mm_unpacklo_ps(x6, ld(s + 96));
        x4 = _mm_unpackhi_ps(x4, ld(s + 96));
        __m128 x8 = x9;
        x8 = _mm_unpacklo_ps(x8, ld(s + 112));
        x9 = _mm_unpackhi_ps(x9, ld(s + 112));
        x10 = _mm_unpackhi_ps(x10, x1a);
        x5 = _mm_unpacklo_ps(x5, x1a);
        __m128 x0 = _mm_movelh_ps(x10, x9);
        __m128 x1 = _mm_movelh_ps(x5, x8);
        x7 = _mm_unpacklo_ps(x7, x3);
        x8 = _mm_movehl_ps(x8, x5);
        x11 = _mm_movelh_ps(x11, x4);
        x9 = _mm_movehl_ps(x9, x10);
        x11 = _mm_add_ps(x11, x0);
        x0 = _mm_movelh_ps(x7, x6);
        x6 = _mm_movehl_ps(x6, x7);
        x1 = _mm_add_ps(x1, x0);
        x8 = _mm_add_ps(x8, x6);
        x11 = _mm_add_ps(x11, x1);
        x8 = _mm_add_ps(x8, x9);
        x11 = _mm_add_ps(x11, x8);
        x11 = _mm_mul_ps(x11, k1(0x3ec1848fu));
        st(out + 16 * static_cast<std::size_t>(i), x11);
    }
}

void nv_d4b9a0(const char* in, char* saida, u32 n) {
    n >>= 2;
    if (n == 0) return;
    char* out0 = rp(saida, 0);
    char* out1 = rp(saida, 8);
    const __m128 k12 = k1(0x3f350481u), k13 = k1(0x3f189375u);
    for (u32 i = 0; i < n; i++) {
        const char* s = in + 128 * static_cast<std::size_t>(i);
        __m128 x11 = ld(s), x6 = x11, x9 = ld(s + 16), x3 = ld(s + 32), x7 = x9;
        x11 = _mm_unpackhi_ps(x11, x3);
        const __m128 x1a = ld(s + 48);
        __m128 x4 = ld(s + 64), x10 = ld(s + 80), x5 = x4;
        x5 = _mm_unpacklo_ps(x5, ld(s + 96));
        x4 = _mm_unpackhi_ps(x4, ld(s + 96));
        __m128 x8 = x10;
        x10 = _mm_unpackhi_ps(x10, ld(s + 112));
        x8 = _mm_unpacklo_ps(x8, ld(s + 112));
        x9 = _mm_unpackhi_ps(x9, x1a);
        x7 = _mm_unpacklo_ps(x7, x1a);
        __m128 x2 = _mm_movelh_ps(x9, x10);
        __m128 x1 = _mm_movelh_ps(x7, x8);
        x10 = _mm_movehl_ps(x10, x9);
        x11 = _mm_movelh_ps(x11, x4);
        x8 = _mm_movehl_ps(x8, x7);
        x1 = _mm_add_ps(x1, x11);
        x6 = _mm_unpacklo_ps(x6, x3);
        x8 = _mm_add_ps(x8, x11);
        x2 = _mm_mul_ps(x2, k13);
        __m128 x0 = x6;
        x10 = _mm_mul_ps(x10, k13);
        x0 = _mm_movelh_ps(x0, x5);
        x5 = _mm_movehl_ps(x5, x6);
        x2 = _mm_add_ps(x2, x0);
        x1 = _mm_mul_ps(x1, k12);
        x8 = _mm_mul_ps(x8, k12);
        x10 = _mm_add_ps(x10, x5);
        x2 = _mm_add_ps(x2, x1);
        x10 = _mm_add_ps(x10, x8);
        st(out0 + 16 * static_cast<std::size_t>(i), x2);
        st(out1 + 16 * static_cast<std::size_t>(i), x10);
    }
}

// 0x140d4c930: intercala 8 canais (ponteiros em in[0..7]) em frames de 8.
void nv_d4c930(const char* in, char* out, u32 n) {
    n >>= 2;
    for (u32 i = 0; i < n; i++) {
        const std::size_t o = 16 * static_cast<std::size_t>(i);
        __m128 ch[8];
        for (int c = 0; c < 8; c++) ch[c] = ld(rp(in, 8 * c) + o);
        char* d = out + 128 * static_cast<std::size_t>(i);
        for (int f = 0; f < 4; f++) {
            float v[8];
            for (int c = 0; c < 8; c++) std::memcpy(&v[c], reinterpret_cast<char*>(&ch[c]) + 4 * f, 4);
            std::memcpy(d + 32 * f, v, 32);
        }
    }
}

// 0x140d68790: passo de borboleta (MDCT) de trás p/ frente, 8 floats por vez.
void nv_d68790(const char* tw, char* data, int n, int passo) {
    const std::int64_t s = passo;
    std::int64_t lo = static_cast<std::int64_t>((static_cast<std::int64_t>(n) >> 1) - 8) * 4;
    const std::int64_t dist = static_cast<std::int64_t>(n) * 4 - 32 - lo;
    const char* t = tw + 12 * s;
    const std::int64_t adv = static_cast<std::int64_t>(static_cast<std::int32_t>(passo * 4)) * 4;
    const __m128 sinal = k4(0, 0x80000000u, 0, 0x80000000u);
    do {
        char* L = data + lo;
        char* H = L + dist;
        __m128 x3 = ld(L), x5 = ld(L + 16), x2 = ld(H), x10 = ld(H + 16);
        x2 = _mm_sub_ps(x2, x3);
        __m128 x7 = ld(t);
        x10 = _mm_sub_ps(x10, x5);
        x7 = _mm_shuffle_ps(x7, ld(t - 4 * s), 0x44);
        __m128 x9 = ld(t - 8 * s);
        __m128 x1 = x7;
        x9 = _mm_shuffle_ps(x9, ld(t - 12 * s), 0x44);
        t += adv;
        __m128 x0 = x2;
        x1 = _mm_xor_ps(x1, sinal);
        const __m128 x8 = _mm_xor_ps(sinal, x9);
        x3 = _mm_add_ps(x3, ld(H));
        x0 = _mm_shuffle_ps(x0, x2, 0xf5);
        x7 = _mm_shuffle_ps(x7, x7, 0xb1);
        x7 = _mm_mul_ps(x7, x0);
        x0 = x10;
        st(H, x3);
        x5 = _mm_add_ps(x5, ld(H + 16));
        x0 = _mm_shuffle_ps(x0, x10, 0xf5);
        x2 = _mm_shuffle_ps(x2, x2, 0xa0);
        x10 = _mm_shuffle_ps(x10, x10, 0xa0);
        x9 = _mm_shuffle_ps(x9, x9, 0xb1);
        st(H + 16, x5);
        x2 = _mm_mul_ps(x2, x1);
        x10 = _mm_mul_ps(x10, x8);
        x0 = _mm_mul_ps(x0, x9);
        x7 = _mm_add_ps(x7, x2);
        x0 = _mm_add_ps(x0, x10);
        st(L, x7);
        st(L + 16, x0);
        lo -= 32;
    } while (lo >= 0);
}

// 0x140d4a6d0: multiplicação com janela deslizante de 4 em 4 floats.
void nv_d4a6d0(const char* in, char* out, const char* in2, int n) {
    const int meio = n / 2;
    __m128 x7 = ld(in + static_cast<std::int64_t>(meio * 2) * 4);
    if (meio <= 0) return;
    const __m128 k8 = k4(0x80000000u, 0, 0, 0x80000000u);
    const __m128 k9 = k4(0xbf800000u, 0, 0x3f800000u, 0);
    const __m128 k10 = k4(0x80000000u, 0, 0x80000000u, 0);
    const __m128 k11 = k4(0, 0x80000000u, 0, 0x80000000u);
    const char* rev = in - 16 + static_cast<std::int64_t>(meio) * 8;
    const int it = ((meio - 1) >> 1) + 1;
    for (int i = 0; i < it; i++) {
        __m128 x5 = ld(in2 + 16 * i);
        const __m128 x0r = ld(rev);
        rev -= 16;
        const __m128 x3 = ld(in + 16 * i);
        x7 = _mm_shuffle_ps(x7, x0r, 0xe4);
        __m128 x6 = x5;
        x6 = _mm_shuffle_ps(x6, x5, 0x44);
        __m128 x2 = x7;
        __m128 x4 = x2;
        x5 = _mm_shuffle_ps(x5, x5, 0xee);
        x4 = _mm_shuffle_ps(x4, x2, 0xf5);
        x6 = _mm_add_ps(x6, k9);
        x2 = _mm_shuffle_ps(x2, x2, 0xa0);
        x5 = _mm_add_ps(x5, k9);
        x7 = x0r;
        x4 = _mm_xor_ps(x4, k11);
        x6 = _mm_xor_ps(x6, k8);
        x5 = _mm_xor_ps(x5, k8);
        __m128 x1 = x6, x0 = x6;
        x1 = _mm_shuffle_ps(x1, x5, 0xee);
        x1 = _mm_mul_ps(x1, x2);
        x2 = x3;
        x0 = _mm_shuffle_ps(x0, x5, 0xbb);
        x4 = _mm_mul_ps(x4, x0);
        x0 = x6;
        x2 = _mm_shuffle_ps(x2, x3, 0xb1);
        x2 = _mm_xor_ps(x2, k10);
        x0 = _mm_shuffle_ps(x0, x5, 0x55);
        x2 = _mm_mul_ps(x2, x0);
        x4 = _mm_add_ps(x4, x1);
        x6 = _mm_shuffle_ps(x6, x5, 0x00);
        x6 = _mm_mul_ps(x6, x3);
        x4 = _mm_add_ps(x4, x2);
        x4 = _mm_add_ps(x4, x6);
        st(out + 16 * i, x4);
    }
}

// 0x140e583e0: AABB varrida por 2 matrizes (A,B) + raio obj+0xc.
char* nv_e583e0(const char* obj, char* out, const char* A, const char* B) {
    __m128 x2 = _mm_set_ss(rf(obj, 0xc));
    __m128 x7 = ld(obj + 0x20), x6 = x7;
    __m128 x10 = ld(obj + 0x10), x8 = x10;
    __m128 x11 = x7, x13 = x10;
    x13 = SPLAT(x13, 0);
    x11 = SPLAT(x11, 0);
    __m128 x12 = x13;
    x12 = _mm_mul_ps(x12, ld(A));
    __m128 x9 = x11;
    x13 = _mm_mul_ps(x13, ld(B));
    x9 = _mm_mul_ps(x9, ld(A));
    x11 = _mm_mul_ps(x11, ld(B));
    x8 = SPLAT(x8, 1);
    x6 = SPLAT(x6, 1);
    __m128 x0 = x8;
    x0 = _mm_mul_ps(x0, ld(A + 16));
    x8 = _mm_mul_ps(x8, ld(B + 16));
    x10 = SPLAT(x10, 2);
    x12 = _mm_add_ps(x12, x0);
    x7 = SPLAT(x7, 2);
    __m128 x1 = x10;
    x2 = SPLAT(x2, 0);
    x1 = _mm_mul_ps(x1, ld(A + 32));
    x13 = _mm_add_ps(x13, x8);
    x10 = _mm_mul_ps(x10, ld(B + 32));
    x0 = x6;
    x0 = _mm_mul_ps(x0, ld(A + 16));
    x6 = _mm_mul_ps(x6, ld(B + 16));
    x12 = _mm_add_ps(x12, x1);
    x13 = _mm_add_ps(x13, x10);
    x9 = _mm_add_ps(x9, x0);
    x1 = x7;
    x7 = _mm_mul_ps(x7, ld(B + 32));
    x1 = _mm_mul_ps(x1, ld(A + 32));
    x11 = _mm_add_ps(x11, x6);
    x12 = _mm_add_ps(x12, ld(A + 48));
    x13 = _mm_add_ps(x13, ld(B + 48));
    x9 = _mm_add_ps(x9, x1);
    x11 = _mm_add_ps(x11, x7);
    x1 = x12;
    x0 = x13;
    x9 = _mm_add_ps(x9, ld(A + 48));
    x11 = _mm_add_ps(x11, ld(B + 48));
    x12 = _mm_max_ps(x12, x9);
    x13 = _mm_max_ps(x13, x11);
    x1 = _mm_min_ps(x1, x9);
    x12 = _mm_max_ps(x12, x13);
    x0 = _mm_min_ps(x0, x11);
    x12 = _mm_add_ps(x12, x2);
    x1 = _mm_min_ps(x1, x0);
    st(out + 0x10, x12);
    x1 = _mm_sub_ps(x1, x2);
    st(out, x1);
    return out;
}

// 0x140e69ff0: impulso de restrição entre 2 corpos (velocidades via solver+0x48).
void nv_e69ff0(char* c, char* solver, const char* j) {
    char* v = rp(solver, 0x48);
    __m128 x4 = ld(c + 0x50);
    const std::int64_t ia = static_cast<std::int64_t>(static_cast<std::int32_t>(rd(j, 0xb8))) * 32;
    const std::int64_t ib = static_cast<std::int64_t>(static_cast<std::int32_t>(rd(j, 0xbc))) * 32;
    const float f7 = rf(j, 0x80), f11 = rf(j, 0x84);
    __m128 x6 = ld(v + ia);
    const __m128 x9 = ld(v + ib), x10 = ld(v + ib + 16);
    __m128 x1 = x9, x8 = ld(v + ia + 16);
    x1 = _mm_sub_ps(x1, x6);
    __m128 x3 = x8, x2 = x10;
    x2 = _mm_mul_ps(x2, ld(c + 0x70));
    x3 = _mm_mul_ps(x3, ld(c + 0x60));
    x1 = _mm_mul_ps(x1, x4);
    __m128 x5 = SPLAT(x1, 1);
    __m128 x0 = SPLAT(x1, 0);
    x5 = _mm_add_ps(x5, x0);
    x1 = SPLAT(x1, 2);
    x0 = SPLAT(x2, 0);
    x5 = _mm_add_ps(x5, x1);
    x1 = SPLAT(x2, 1);
    x1 = _mm_add_ps(x1, x0);
    x2 = SPLAT(x2, 2);
    x0 = SPLAT(x3, 0);
    x1 = _mm_add_ps(x1, x2);
    x2 = SPLAT(x3, 1);
    x2 = _mm_add_ps(x2, x0);
    x3 = SPLAT(x3, 2);
    x0 = _mm_sub_ps(_mm_setzero_ps(), ld(c + 0xc0));
    x5 = _mm_add_ps(x5, x1);
    x2 = _mm_add_ps(x2, x3);
    x5 = _mm_sub_ps(x5, x2);
    x5 = _mm_mul_ps(x5, x0);
    x4 = _mm_mul_ps(x4, x5);
    x0 = x5;
    x0 = _mm_add_ps(x0, ld(c + 0xa0));
    x1 = x5;
    st(c + 0xa0, x0);
    x1 = _mm_mul_ps(x1, ld(c + 0x80));
    v = rp(solver, 0x48);
    x5 = _mm_mul_ps(x5, ld(c + 0x90));
    x0 = _mm_set1_ps(f7);
    x8 = _mm_sub_ps(x8, x1);
    x0 = _mm_mul_ps(x0, x4);
    x5 = _mm_add_ps(x5, x10);
    x6 = _mm_sub_ps(x6, x0);
    x0 = _mm_set1_ps(f11);
    x0 = _mm_mul_ps(x0, x4);
    st(v + ia, x6);
    x0 = _mm_add_ps(x0, x9);
    st(rp(solver, 0x48) + ia + 16, x8);
    st(rp(solver, 0x48) + ib, x0);
    st(rp(solver, 0x48) + ib + 16, x5);
}

// 0x140dffca0: avança iterador de hash até nó com chave ctx+0x38; copia p/ ret.
char* nv_dffca0(char* ret, char* it, const char* fim, const char* ctx) {
    u64 cur = rq(it, 0);
    const u64 end = rq(fim, 0);
    if (cur != end) {
        const u64 chave = rq(ctx, 0x38);
        do {
            const char* no = reinterpret_cast<const char*>(cur);
            if (rq(no, 0x40) == chave) break;
            u64 prox = rq(no, 0);
            wq(it, 0, prox);
            cur = prox;
            if (prox == 0) {
                u64 b = rq(it, 8) + 8;
                const u64 bfim = rq(it, 0x10);
                wq(it, 8, b);
                while (b < bfim) {
                    cur = rq(reinterpret_cast<const char*>(b), 0);
                    wq(it, 0, cur);
                    if (cur != 0) break;
                    b += 8;
                    wq(it, 8, b);
                }
            }
        } while (cur != end);
    }
    u64 t[3];
    std::memcpy(t, it, 24);
    std::memcpy(ret, t, 24);
    return ret;
}

// 0x140e7fe20: espalha floats/vetores de elementos (0x1f0 B) p/ seus destinos.
void nv_e7fe20(char* obj) {
    for (int i = 0; i < static_cast<std::int32_t>(rd(obj, 0x30)); i++) {
        const std::size_t be = 0x1f0 * static_cast<std::size_t>(i);
        char* e = rp(obj, 0x10) + be;
        char* d = rp(e, 0x1d0);
        for (int k = 0; k < static_cast<std::int32_t>(rd(e, 0x1ec)); k++) {
            const std::int64_t idx = static_cast<std::int32_t>(rd(e, 0x1e8)) + static_cast<std::int64_t>(k);
            wf(d, 0x14 + 0x30 * k, rf(rp(obj, 0x20), static_cast<int>(idx * 0x60 + 0x4c)));
        }
        __m128 x0 = ld(e + 0x190);
        __m128 x1 = SPLAT(x0, 1);
        x1 = _mm_mul_ps(x1, ld(e + 0xe0));
        x0 = SPLAT(x0, 0);
        x0 = _mm_mul_ps(x0, ld(e + 0xd0));
        x1 = _mm_add_ps(x1, x0);
        st(d + 0xd0, x1);
        wf(d, 0xf0, rf(e, 0x19c));
        st(d + 0xe0, ld(e + 0x1a0));
    }
}

// 0x140d4db40: float -> int16 com saturação e strides.
void nv_d4db40(char* out, const char* in, int n, int so, int si, float esc) {
    for (int i = 0; i < n; i++) {
        const int v = _mm_cvttss_si32(_mm_mul_ss(_mm_set_ss(esc), _mm_set_ss(rf(in, 4 * i * si))));
        ws(out, 2 * static_cast<std::int64_t>(i) * so,
           static_cast<short>(std::clamp(v, -32768, 32767)));
    }
}

// 0x140d4bb20 / bcb0 / b110 / b290 / b4b0 / b7a0: downmixes SoA. `in` é
// intercalado, saídas são planos separados (ponteiros em saida[0..]).
template <int CH>
inline void transp(const char* s, __m128 (&c)[CH]) {
    for (int ch = 0; ch < CH; ch++)
        c[ch] = _mm_setr_ps(rf(s, 4 * ch), rf(s, 4 * (CH + ch)), rf(s, 4 * (2 * CH + ch)),
                            rf(s, 4 * (3 * CH + ch)));
}
inline __m128 mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
inline __m128 add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
template <int CH, int OUT, class Mix>
void mixa(const char* in, const char* saida, u32 n, Mix mix) {
    n >>= 2;
    if (n == 0) return;
    char* out[OUT];
    for (int k = 0; k < OUT; k++) out[k] = rp(saida, 8 * k);
    for (u32 i = 0; i < n; i++) {
        const char* s = in + 16 * CH * static_cast<std::size_t>(i);
        __m128 c[CH], r[OUT];
        transp<CH>(s, c);
        mix(c, r);
        for (int k = 0; k < OUT; k++) st(out[k] + 16 * static_cast<std::size_t>(i), r[k]);
    }
}

void nv_d4bb20(const char* in, char* saida, u32 n) {
    const __m128 k7 = k1(0x3f762b6bu), k8 = k1(0x3f75d639u), k9 = k1(0x3ed85f07u), k10 = k1(0x3e8c985fu);
    mixa<4, 6>(in, saida, n, [&](auto& c, auto& r) {
        r[0] = mul(c[0], k7);
        r[1] = mul(c[1], k7);
        r[2] = _mm_setzero_ps();
        r[3] = _mm_setzero_ps();
        r[4] = add(add(mul(c[2], k8), mul(c[0], k10)), mul(c[3], k9));
        r[5] = add(add(mul(c[1], k10), mul(c[2], k9)), mul(c[3], k8));
    });
}

void nv_d4bcb0(const char* in, char* saida, u32 n) {
    const __m128 k7 = k1(0x3f7068dcu), k8 = k1(0x3eaff972u);
    mixa<4, 8>(in, saida, n, [&](auto& c, auto& r) {
        r[0] = mul(c[0], k7);
        r[1] = mul(c[1], k7);
        r[2] = _mm_setzero_ps();
        r[3] = _mm_setzero_ps();
        r[4] = mul(add(c[2], c[0]), k8);
        r[5] = mul(add(c[3], c[1]), k8);
        r[6] = mul(c[2], k7);
        r[7] = mul(c[3], k7);
    });
}

void nv_d4b110(const char* in, char* saida, u32 n) {
    const __m128 k8 = k1(0x3f61ff2eu), k9 = k1(0x3ef07c85u);
    mixa<6, 8>(in, saida, n, [&](auto& c, auto& r) {
        for (int k = 0; k < 4; k++) r[k] = c[k];
        r[4] = mul(c[4], k8);
        r[5] = mul(c[5], k8);
        r[6] = mul(c[4], k9);
        r[7] = mul(c[5], k9);
    });
}

void nv_d4b290(const char* in, char* saida, u32 n) {
    const __m128 k12 = k1(0x3ebc0ebfu), k13 = k1(0x3f6e147bu), k14 = k1(0x3f333333u),
                 k15 = k1(0x3eeb851fu);
    mixa<8, 6>(in, saida, n, [&](auto& c, auto& r) {
        r[0] = add(c[0], mul(c[4], k12));
        r[1] = add(c[1], mul(c[5], k12));
        r[2] = c[2];
        r[3] = c[3];
        r[4] = add(add(mul(c[7], k15), mul(c[6], k14)), mul(c[4], k13));
        r[5] = add(add(mul(c[6], k15), mul(c[7], k14)), mul(c[5], k13));
    });
}

void nv_d4b4b0(const char* in, char* saida, u32 n) {
    mixa<8, 8>(in, saida, n, [](auto& c, auto& r) {
        for (int k = 0; k < 8; k++) r[k] = c[k];
    });
}

void nv_d4b7a0(const char* in, char* saida, u32 n) {
    const __m128 k0 = k1(0x3f350481u), k14 = k1(0x3f774539u), k15 = k1(0x3e84816fu);
    mixa<8, 4>(in, saida, n, [&](auto& c, auto& r) {
        const __m128 c2 = mul(c[2], k0), c4 = mul(c[4], k0), c5 = mul(c[5], k0);
        r[0] = add(add(add(mul(c[1], k15), mul(c[0], k14)), c2), c4);
        r[1] = add(add(add(mul(c[0], k15), mul(c[1], k14)), c2), c5);
        r[2] = add(add(mul(c[7], k15), mul(c[6], k14)), c4);
        r[3] = add(add(mul(c[6], k15), mul(c[7], k14)), c5);
    });
}

// 0x140eaca30: quaternion + escala + translação -> matriz 4x4.
void nv_eaca30(const char* q, char* out) {
    const float y = rf(q, 4), z = rf(q, 8), x = rf(q, 0), w = rf(q, 12);
    const float wy = fmul(w, y);
    float zz = fmul(z, z);
    const float wz = fmul(w, z);
    zz = fadd(zz, zz);
    float yx = fmul(y, x);
    float yy = fmul(y, y);
    float zy = fmul(z, y);
    const float zx = fmul(z, x);
    yy = fadd(yy, yy);
    const float wx = fmul(w, x);
    float xx = fmul(x, x);
    float s = rf(q, 0x1c);
    float t = fadd(yy, zz);
    wd(out, 0xc, 0);
    xx = fadd(xx, xx);
    const float s2 = fadd(s, s);
    float d0 = fsub(1.0f, t);
    const float a = fadd(wz, yx);
    yx = fsub(yx, wz);
    zz = fadd(zz, xx);
    yy = fadd(yy, xx);
    d0 = fmul(d0, s);
    const float a2 = fmul(a, s2);
    wf(out, 0, d0);
    float m = fsub(zx, wy);
    yx = fmul(yx, s2);
    wf(out, 4, a2);
    float n = fadd(wy, zx);
    float d2 = fsub(1.0f, yy);
    wf(out, 0x10, yx);
    float d1 = fsub(1.0f, zz);
    m = fmul(m, s2);
    n = fmul(n, s2);
    wf(out, 8, m);
    d1 = fmul(d1, rf(q, 0x1c));
    float u = fadd(wx, zy);
    wd(out, 0x1c, 0);
    wf(out, 0x20, n);
    zy = fsub(zy, wx);
    wf(out, 0x14, d1);
    u = fmul(u, s2);
    zy = fmul(zy, s2);
    wf(out, 0x18, u);
    wf(out, 0x24, zy);
    d2 = fmul(d2, rf(q, 0x1c));
    wd(out, 0x2c, 0);
    wf(out, 0x28, d2);
    wd(out, 0x30, rd(q, 0x10));
    wd(out, 0x34, rd(q, 0x14));
    wd(out, 0x38, rd(q, 0x18));
    wd(out, 0x3c, 0x3f800000u);
}

// 0x140d6b620: pós-processamento de FFT real (split) in-place.
void nv_d6b620(const char* obj, char* data) {
    const std::int64_t n = static_cast<std::int32_t>(rd(obj, 0));
    const char* idx = rp(obj, 0x10);
    const char* tw = rp(obj, 8) + n * 4;
    char* hi = data + (n >> 1) * 4;
    char* lo = data;
    char* topo = hi + 12;
    auto meia = [&](int h, char* a, char* a1, char* b0, char* b1) {
        const std::int64_t i1 = static_cast<std::int32_t>(rd(idx, 8 * h + 4));
        const std::int64_t i0 = static_cast<std::int32_t>(rd(idx, 8 * h));
        const float c1 = rf(tw, 8 * h + 4), c0 = rf(tw, 8 * h);
        const float q = rf(hi + i1 * 4, 4), p = rf(hi + i0 * 4, 4), r = rf(hi + i0 * 4, 0);
        const float dif = fsub(p, q);
        const float soma = fadd(r, rf(hi + i1 * 4, 0));
        const float rm = fsub(r, rf(hi + i1 * 4, 0));
        const float qp = fadd(q, p);
        float u = fmul(c1, dif);
        float v = fmul(c1, soma);
        u = fadd(u, fmul(c0, soma));
        const float m = fmul(qp, 0.5f);
        const float w = fmul(c0, dif);
        const float k = fmul(rm, 0.5f);
        v = fsub(v, w);
        wf(a, 0, fadd(u, m));
        wf(b0, 0, fsub(m, u));
        wf(a1, 0, fadd(v, k));
        wf(b1, 0, fsub(v, k));
    };
    for (;;) {
        topo -= 16;
        meia(0, lo, lo + 4, topo - 4, topo);
        meia(1, lo + 8, lo + 12, topo - 12, topo - 8);
        idx += 16;
        tw += 16;
        lo += 16;
        if (!(lo < topo - 12)) break;
    }
}

// 0x140d446a0: reamostragem linear mono float, posição 32.32.
void nv_d446a0(char* out, int n, const char* tab, char* pos, const char* passo) {
    for (int i = 0; i < n; i++) {
        const float f = fmul(static_cast<float>(rd(pos, 0)), k_frac);
        const u64 j = rd(pos, 4);
        const float g = fsub(1.0f, f);
        const float a = fmul(g, rf(tab + 4 * j, 0));
        const float b = fmul(f, rf(tab + 4 * static_cast<u64>(static_cast<u32>(j + 1)), 0));
        wf(out, 4 * i, fadd(a, b));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140d44850: idem estéreo intercalado.
void nv_d44850(char* out, int n, const char* tab, char* pos, const char* passo) {
    for (int i = 0; i < n; i++) {
        const float f = fmul(static_cast<float>(rd(pos, 0)), k_frac);
        const u32 j = rd(pos, 4) * 2u;
        const float g = fsub(1.0f, f);
        auto t = [&](u32 d) { return rf(tab + 4 * static_cast<u64>(j + d), 0); };
        const float l = fadd(fmul(f, t(2)), fmul(g, t(0)));
        const float r = fadd(fmul(f, t(3)), fmul(g, t(1)));
        wf(out, 8 * i, l);
        wf(out, 8 * i + 4, r);
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140d45710: float -> int16 (arredonda + satura) com strides.
void nv_d45710(char* out, const char* in, int n, int so, int si, float esc) {
    const int blocos = n > 3 ? n & ~3 : 0;
    auto conv = [&](int i) {
        const int v = _mm_cvtss_si32(_mm_mul_ss(_mm_set_ss(rf(in, 4 * i * si)), _mm_set_ss(esc)));
        return static_cast<short>(std::clamp(v, -32768, 32767));
    };
    auto grava = [&](int i, short v) { ws(out, 2 * static_cast<std::int64_t>(i) * so, v); };
    for (int i = 0; i < blocos; i++) grava(i, conv(i));
    // cauda grava do último p/ o primeiro (observável quando so==0)
    for (int i = n - 1; i >= blocos; i--) grava(i, conv(i));
}

// 0x140d46250: reamostragem sem interpolação int16->float (grupos de 4 + cauda).
void nv_d46250(char* out, int n, const char* tab, char* pos, const char* passo) {
    const u64 p = rq(passo, 0), base = rq(pos, 0);
    u64 l[4] = {base, base + p, base + p * 2, base + p * 3};
    int feito = 0;
    if (n - 3 > 0) {
        const u32 g = (static_cast<u32>(n - 4) >> 2) + 1;
        feito = static_cast<int>(g * 4);
        for (u32 k = 0; k < g; k++, out += 16) {
            float v[4];
            for (int c = 0; c < 4; c++) {
                const std::int64_t i = static_cast<std::int32_t>(l[c] >> 32);
                v[c] = static_cast<float>(rs(tab, i * 2));
                l[c] += p * 4;
            }
            st(out, _mm_mul_ps(_mm_loadu_ps(v), k1(0x38000000u)));
        }
    }
    wq(pos, 0, l[0]);
    for (int r = n - feito; r != 0; r--, out += 4) {
        const u64 i = rd(pos, 4);
        wf(out, 0, fmul(static_cast<float>(rs(tab, static_cast<std::int64_t>(i * 2))),
                        3.0517578125e-05f));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140e46ec0: AABB de caixa transformada por duas matrizes.
char* nv_e46ec0(const char* obj, char* out, const char* A, const char* B) {
    const __m128 A0 = ld(A), A1 = ld(A + 16), A2 = ld(A + 32), A3 = ld(A + 48);
    const __m128 B0 = ld(B), B1 = ld(B + 16), B2 = ld(B + 32), B3 = ld(B + 48);
    const __m128 v7 = ld(obj + 0x30), v9 = ld(obj + 0x20), v13 = ld(obj + 0x10);
    const __m128 s70 = SPLAT(v7, 0), s71 = SPLAT(v7, 1), s72 = SPLAT(v7, 2);
    const __m128 s90 = SPLAT(v9, 0), s91 = SPLAT(v9, 1), s92 = SPLAT(v9, 2);
    const __m128 s130 = SPLAT(v13, 0), s131 = SPLAT(v13, 1), s132 = SPLAT(v13, 2);
    __m128 x5 = add(add(add(mul(s130, A0), mul(s131, A1)), mul(s132, A2)), A3);
    const __m128 x14 = add(add(add(mul(s90, A0), mul(s91, A1)), mul(s92, A2)), A3);
    const __m128 x10 = add(add(add(mul(s70, A0), mul(s71, A1)), mul(s72, A2)), A3);
    __m128 x4 = add(add(add(mul(s130, B0), mul(s131, B1)), mul(s132, B2)), B3);
    const __m128 x15 = add(add(add(mul(s90, B0), mul(s91, B1)), mul(s92, B2)), B3);
    const __m128 x11 = add(add(add(mul(s70, B0), mul(s71, B1)), mul(s72, B2)), B3);
    __m128 x2 = x5, x0 = x2, x1 = x4;
    x0 = _mm_min_ps(x0, x14);
    x2 = _mm_max_ps(x2, x14);
    x1 = _mm_min_ps(x1, x15);
    x4 = _mm_max_ps(x4, x15);
    x0 = _mm_min_ps(x0, x10);
    x1 = _mm_min_ps(x1, x11);
    x4 = _mm_max_ps(x4, x11);
    x2 = _mm_max_ps(x2, x10);
    x0 = _mm_min_ps(x0, x1);
    x2 = _mm_max_ps(x2, x4);
    st(out, x0);
    st(out + 0x10, x2);
    return out;
}

// 0x140e617b0: menor distância (w - dot3) entre ponto e lista de planos.
float nv_e617b0(const char* obj) {
    const int n = static_cast<std::int32_t>(rd(obj, 0x44));
    float m = k_min;
    if (n <= 0) return m;
    const char* pl = rp(obj, 0x28);
    const __m128 pt = ld(obj + 0x10);
    for (int i = 0; i < n; i++) {
        const __m128 v = ld(pl + 16 * i);
        const __m128 p = _mm_mul_ps(v, pt);
        const float soma = fadd(fadd(_mm_cvtss_f32(SPLAT(p, 1)), _mm_cvtss_f32(p)),
                                _mm_cvtss_f32(SPLAT(p, 2)));
        const float d = fsub(_mm_cvtss_f32(SPLAT(v, 3)), soma);
        m = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(d)));
    }
    return m;
}

// 0x140da4150: insere (x, w) em duas listas ordenadas de entradas de 32 B.
void nv_da4150(u8 flag, u32 n, const char* pts, char* la, char* lb) {
    int ca = static_cast<std::int32_t>(rd(la, 0)), cb = static_cast<std::int32_t>(rd(lb, 0));
    if (n > 1) {
        bool primeiro = true;
        for (u32 it = ((n - 2) >> 1) + 1; it != 0; it--, pts += 4) {
            const bool emA = !primeiro && flag == 0;
            int y, w;
            char* e;
            if (emA) {
                y = rs(pts, 0);
                w = rs(pts, 2) - y;
                e = la + 4;
            } else {
                y = rs(pts, 2);
                w = rs(pts, 0) - y;
                e = lb + 4;
                primeiro = false;
            }
            u32 resta = static_cast<u32>(emA ? ca : cb);
            bool igual = false;
            while (resta != 0) {
                const int k = static_cast<std::int32_t>(rd(e, 0));
                if (y < k) break;
                if (y == k) {
                    const int atual = static_cast<std::int32_t>(rd(e, 4));
                    if (w < 0 ? w < atual : w > atual) wd(e, 4, static_cast<u32>(w));
                    igual = true;
                    break;
                }
                e += 32;
                resta--;
            }
            if (igual) continue;
            for (u32 k = resta; k != 0; k--) std::memmove(e + 32 * static_cast<u64>(k), e + 32 * static_cast<u64>(k - 1), 32);
            wd(e, 0, static_cast<u32>(y));
            wd(e, 4, static_cast<u32>(w));
            (emA ? ca : cb)++;
        }
    }
    wd(la, 0, static_cast<u32>(ca));
    wd(lb, 0, static_cast<u32>(cb));
}

// 0x140e50af0: DFS recursivo em malha half-edge (horizonte de casco convexo).
// face: +0 1ª aresta, +0x20 normal, +0x50 offset, +0x68 marca.
// aresta: +8 face, +0x18 próxima, +0x20 gêmea.
void nv_e50af0(char* ctx, const char* plano, char* ini, char* face) {
    wd(face, 0x68, 2);
    wp(ctx, 0x828 + 8 * static_cast<std::int32_t>(rd(ctx, 0xc28)), face);
    wd(ctx, 0xc28, rd(ctx, 0xc28) + 1);
    char* fim = ini;
    char* e;
    if (ini == nullptr) {
        fim = rp(face, 0);
        e = fim;
    } else {
        e = rp(ini, 0x18);
    }
    do {
        char* gemea = rp(e, 0x20);
        char* f = rp(gemea, 8);
        if (rd(f, 0x68) == 0) {
            const __m128 p = _mm_mul_ps(ld(f + 0x20), ld(plano));
            __m128 d = _mm_add_ps(SPLAT(p, 1), SPLAT(p, 0));
            d = _mm_add_ps(d, SPLAT(p, 2));
            d = _mm_sub_ps(d, ld(f + 0x50));
            if (_mm_movemask_ps(_mm_cmplt_ps(ld(ctx + 0xc50), d)) == 0xf) {
                nv_e50af0(ctx, plano, gemea, f);
            } else {
                wp(ctx, 0x20 + 8 * static_cast<std::int32_t>(rd(ctx, 0x420)), e);
                wd(ctx, 0x420, rd(ctx, 0x420) + 1);
            }
        }
        e = rp(e, 0x18);
    } while (e != fim);
}

// 0x140eb4210: busca recursiva do nó-folha mais próximo (árvore de esferas).
char* nv_eb4210(void* self, char* no, const char* q, char* melhor) {
    if (no == nullptr) return nullptr;
    float dy = fsub(rf(q, 4), rf(no, 4));
    float dx = fsub(rf(q, 0), rf(no, 0));
    float dz = fsub(rf(q, 8), rf(no, 8));
    float r = fadd(rf(no, 12), rf(q, 12));
    dy = fmul(dy, dy);
    dx = fmul(dx, dx);
    dz = fmul(dz, dz);
    dy = fadd(dy, dx);
    r = fmul(r, r);
    dy = fadd(dy, dz);
    dy = fsub(dy, r);
    if (dy >= rf(melhor, 0)) return nullptr;
    int filhos = 2;
    if (rq(no, 0x28) == 0) {
        if (rq(no, 0x20) == 0) {
            wf(melhor, 0, dy);
            return no;
        }
        filhos = 1;
    }
    char* res = nullptr;
    for (int i = 0; i < filhos; i++) {
        char* c = rp(no, 0x20 + 8 * i);
        if (c == q) continue;
        if (char* a = nv_eb4210(self, c, q, melhor)) res = a;
    }
    return res;
}

// ---- casos ----
using FI2 = int(MS*)(void*, void*);
using F4P = void(MS*)(void*, void*, void*, void*);
using FEB = void(MS*)(void*, void*, void*, void*, float, void*);
using FWV = void(MS*)(void*, int);
using FRS = void(MS*)(void*, int, void*, void*, void*);
using FMX = void(MS*)(void*, void*, u32, void*, u64, u64, int);
using F3U = void(MS*)(void*, void*, u32);
using FBF = void(MS*)(void*, void*, int, int);
using FWN = void(MS*)(void*, void*, void*, int);
using FBB = void*(MS*)(void*, void*, void*, void*);
using F3P = void(MS*)(void*, void*, void*);
using FPC = void(MS*)(void*, void*, int, int, int, float);

void run(long N, u64 seed) {
    auto nada = [](Rng&, char*) {};
    auto ret = [](int v) { return static_cast<u64>(static_cast<u32>(v)); };
    {
        auto o = reinterpret_cast<FI2>(ar.at(0x140f43f20));
        auto s = [](Rng& r, char* m) {
            if (r.g() & 1) wd(m, 0, (r.w() & 0x807fffffu) | 0x7f800000u);
            if ((r.g() & 3) == 0) wd(m, 0, (r.w() & 0x80000000u) | 0x7f800000u);
        };
        roda_g("f43f20", N, seed, false, s,
               [&](char* m) { return ret(o(m, m + 0x40)); },
               [&](char* m) { return ret(nv_f43f20(m, m + 0x40)); });
    }
    // planos @0, ponto/volume @0x100; planos zerados em parte p/ exercitar "dentro".
    auto planos = [](Rng& r, char* m) {
        if (r.g() & 1)
            for (int i = 0; i < 6; i++)
                if (r.g() % 6) wf(m, 16 * i + 12, -1.0e7f);
    };
    auto culling = [&](const char* nome, u64 va, int (*nv)(const char*, const char*)) {
        auto o = reinterpret_cast<FI2>(ar.at(va));
        roda_g(nome, N, seed, false, planos,
               [&](char* m) { return ret(o(m, m + 0x100)); },
               [&](char* m) { return ret(nv(m, m + 0x100)); });
    };
    culling("ead850", 0x140ead850, nv_ead850);
    culling("eae620", 0x140eae620, nv_eae620);
    culling("eae4f0", 0x140eae4f0, nv_eae4f0);
    {
        auto o = reinterpret_cast<FEB>(ar.at(0x140eb52c0));
        float t = 0;
        int dst = 0;
        auto s = [&](Rng& r, char* m) {
            t = (r.g() & 3) ? r.uni(-2.0f, 2.0f) : rf(m, 0x80);
            dst = (r.g() & 3) ? 0x200 : static_cast<int>(r.g() % 16) * 4;
        };
        roda_g("eb52c0", N, seed, false, s,
               [&](char* m) { o(m, m + 16, m + 32, m + 48, t, m + dst); return u64{0}; },
               [&](char* m) { nv_eb52c0(m, m + 16, m + 32, m + 48, t, m + dst); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<FWV>(ar.at(0x140de0f30));
        int n = 0;
        roda_g("de0f30", N, seed, false,
               [&](Rng& r, char*) { n = static_cast<int>(r.g() % 24); },
               [&](char* m) { o(m, n); return u64{0}; },
               [&](char* m) { nv_de0f30(m, n); return u64{0}; });
    }
    {
        // out @0, tabela int16 @0x400, pos @0x800, passo @0x810
        int n = 0;
        auto s = [&](Rng& r, char* m) {
            n = static_cast<int>(r.g() % 13);
            wq(m, 0x800, (static_cast<u64>(r.g() % 8) << 32) | r.w());
            wq(m, 0x810, (static_cast<u64>(r.g() % 2) << 32) | r.w());
            for (int k = 0; k < 0x100; k += 4) wd(m, 0x400 + k, r.w());
        };
        auto caso = [&](const char* nome, u64 va, void (*nv)(char*, int, const char*, char*, const char*)) {
            auto o = reinterpret_cast<FRS>(ar.at(va));
            roda_g(nome, N, seed, false, s,
                   [&](char* m) { o(m, n, m + 0x400, m + 0x800, m + 0x810); return u64{0}; },
                   [&](char* m) { nv(m, n, m + 0x400, m + 0x800, m + 0x810); return u64{0}; });
        };
        caso("d4dd30", 0x140d4dd30, nv_d4dd30);
        caso("d463e0", 0x140d463e0, nv_d463e0);
    }
    {
        // in @0, out @0x400, coef @0x800
        u32 n = 0;
        int flag = 0;
        auto caso = [&](const char* nome, u64 va, u32 nmax, auto nv) {
            auto o = reinterpret_cast<FMX>(ar.at(va));
            roda_g(nome, N / 4, seed, false,
                   [&, nmax](Rng& r, char*) {
                       n = static_cast<u32>(r.g() % (nmax + 1));
                       flag = static_cast<int>(r.g() & 1);
                   },
                   [&](char* m) { o(m, m + 0x400, n, m + 0x800, 0, 0, flag); return u64{0}; },
                   [&](char* m) { nv(m, m + 0x400, n, m + 0x800, flag); return u64{0}; });
        };
        caso("d4d640", 0x140d4d640, 12, nv_d4d640);
        caso("d4d750", 0x140d4d750, 40, nv_d4d750);
        caso("d4da20", 0x140d4da20, 24, nv_d4da20);
        caso("d4d850", 0x140d4d850, 12, nv_d4d850);
        caso("d4d440", 0x140d4d440, 12, nv_d4d440);
    }
    {
        // in @0, out @0x400 (b660/b9a0: ponteiros de saída em 0x800)
        u32 n = 0;
        auto s = [&](Rng& r, char* m) {
            n = static_cast<u32>(r.g() % 25);
            wp(m, 0x800, m + 0x400);
            wp(m, 0x808, m + 0x600);
        };
        auto caso = [&](const char* nome, u64 va, void (*nv)(const char*, char*, u32)) {
            auto o = reinterpret_cast<F3U>(ar.at(va));
            roda_g(nome, N / 4, seed, false, s,
                   [&](char* m) { o(m, m + 0x800, n); return u64{0}; },
                   [&](char* m) { nv(m, m + 0x800, n); return u64{0}; });
        };
        caso("d4b660", 0x140d4b660, nv_d4b660);
        caso("d4b9a0", 0x140d4b9a0, nv_d4b9a0);
    }
    {
        // in @0, até 8 planos de saída @0x400+0x80*k, tabela de ponteiros @0x800
        u32 n = 0;
        auto s8 = [&](Rng& r, char* m) {
            n = static_cast<u32>(r.g() % 25);
            for (int k = 0; k < 8; k++) wp(m, 0x800 + 8 * k, m + 0x400 + 0x80 * k);
        };
        auto caso = [&](const char* nome, u64 va, bool estr, void (*nv)(const char*, char*, u32)) {
            auto o = reinterpret_cast<F3U>(ar.at(va));
            roda_g(nome, N / 4, seed, estr, s8,
                   [&](char* m) { o(m, m + 0x800, n); return u64{0}; },
                   [&](char* m) { nv(m, m + 0x800, n); return u64{0}; });
        };
        caso("d4bb20", 0x140d4bb20, false, nv_d4bb20);
        caso("d4bcb0", 0x140d4bcb0, false, nv_d4bcb0);
        caso("d4b110", 0x140d4b110, false, nv_d4b110);
        caso("d4b290", 0x140d4b290, false, nv_d4b290);
        caso("d4b4b0", 0x140d4b4b0, true, nv_d4b4b0);
        caso("d4b7a0", 0x140d4b7a0, false, nv_d4b7a0);
    }
    {
        // tabela de 8 ponteiros @0, canais @0x100.., out @0x800
        auto o = reinterpret_cast<F3U>(ar.at(0x140d4c930));
        u32 n = 0;
        roda_g("d4c930", N / 4, seed, true,
               [&](Rng& r, char* m) {
                   n = static_cast<u32>(r.g() % 17);
                   for (int c = 0; c < 8; c++) wp(m, 8 * c, m + 0x100 + 0x80 * c);
               },
               [&](char* m) { o(m, m + 0x800, n); return u64{0}; },
               [&](char* m) { nv_d4c930(m, m + 0x800, n); return u64{0}; });
    }
    {
        // twiddle @0, dados @0x900
        auto o = reinterpret_cast<FBF>(ar.at(0x140d68790));
        int n = 0, passo = 0;
        roda_g("d68790", N / 4, seed, false,
               [&](Rng& r, char*) {
                   n = 16 * (1 + static_cast<int>(r.g() % 4));
                   passo = 4 * (1 + static_cast<int>(r.g() % 8));
               },
               [&](char* m) { o(m, m + 0x900, n, passo); return u64{0}; },
               [&](char* m) { nv_d68790(m, m + 0x900, n, passo); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<FWN>(ar.at(0x140d4a6d0));
        int n = 0;
        roda_g("d4a6d0", N / 4, seed, false,
               [&](Rng& r, char*) { n = static_cast<int>(r.g() % 48) - 4; },
               [&](char* m) { o(m + 0x100, m + 0x400, m + 0x800, n); return u64{0}; },
               [&](char* m) { nv_d4a6d0(m + 0x100, m + 0x400, m + 0x800, n); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<FBB>(ar.at(0x140e583e0));
        roda_g("e583e0", N, seed, false, nada,
               [&](char* m) { return end_de(o(m, m + 0x100, m + 0x200, m + 0x300)) - end_de(m); },
               [&](char* m) { return end_de(nv_e583e0(m, m + 0x100, m + 0x200, m + 0x300)) - end_de(m); });
    }
    {
        // restrição @0, solver @0x100, junta @0x200, velocidades @0x400
        auto o = reinterpret_cast<F3P>(ar.at(0x140e69ff0));
        roda_g("e69ff0", N, seed, false,
               [](Rng& r, char* m) {
                   wp(m, 0x148, m + 0x400);
                   wd(m, 0x2b8, static_cast<u32>(r.g() % 4));
                   wd(m, 0x2bc, static_cast<u32>(r.g() % 4));
               },
               [&](char* m) { o(m, m + 0x100, m + 0x200); return u64{0}; },
               [&](char* m) { nv_e69ff0(m, m + 0x100, m + 0x200); return u64{0}; });
    }
    {
        // ret @0, iterador @0x40, fim @0x80, ctx @0xc0, buckets @0x200, nós @0x400
        auto o = reinterpret_cast<FBB>(ar.at(0x140dffca0));
        auto s = [](Rng& r, char* m) {
            constexpr int kNos = 8, kB = 6;
            auto no = [m](u64 i) { return m + 0x400 + 0x80 * i; };
            const u64 chave = r.w();
            wq(m, 0xf8, chave);
            u64 ant = 0;  // encadeia nós 0..7 em buckets crescentes
            int b = 0;
            for (int k = 0; k < kB; k++) wq(m, 0x200 + 8 * k, 0);
            for (int i = 0; i < kNos; i++) {
                wq(no(i), 0, 0);
                wq(no(i), 0x40, (r.g() % 6 == 0) ? chave : chave + 1 + i);
                if (i == 0 || (b < kB - 1 && r.g() % 3 == 0)) {
                    if (i != 0) b += 1 + static_cast<int>(r.g() % (kB - 1 - b));
                    wp(m, 0x200 + 8 * b, no(i));
                } else {
                    wp(no(ant), 0, no(i));
                }
                ant = i;
            }
            const bool vazio = r.g() % 16 == 0;
            wq(m, 0x40, vazio ? 0 : end_de(no(0)));
            wp(m, 0x48, m + 0x200);
            wp(m, 0x50, m + 0x200 + 8 * kB);
            const u64 alvo = r.g() % (2 * kNos);
            wq(m, 0x80, (!vazio && alvo < kNos) ? end_de(no(alvo)) : 0);
        };
        roda_g("dffca0", N / 4, seed, true, s,
               [&](char* m) { return end_de(o(m, m + 0x40, m + 0x80, m + 0xc0)) - end_de(m); },
               [&](char* m) { return end_de(nv_dffca0(m, m + 0x40, m + 0x80, m + 0xc0)) - end_de(m); });
    }
    {
        // obj @0, elementos @0x100, destinos @0x600, tabela @0xa00
        auto o = reinterpret_cast<V1>(ar.at(0x140e7fe20));
        roda_g("e7fe20", N / 4, seed, false,
               [](Rng& r, char* m) {
                   wp(m, 0x10, m + 0x100);
                   wp(m, 0x20, m + 0xa00);
                   wd(m, 0x30, static_cast<u32>(r.g() % 3));
                   for (int i = 0; i < 2; i++) {
                       char* e = m + 0x100 + 0x1f0 * i;
                       wp(e, 0x1d0, m + 0x600 + 0x200 * i);
                       wd(e, 0x1e8, static_cast<u32>(r.g() % 3));
                       wd(e, 0x1ec, static_cast<u32>(r.g() % 4));
                   }
               },
               [&](char* m) { o(m); return u64{0}; },
               [&](char* m) { nv_e7fe20(m); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<FPC>(ar.at(0x140d4db40));
        int n = 0, so = 0, si = 0;
        float esc = 0;
        roda_g("d4db40", N / 4, seed, true,
               [&](Rng& r, char* m) {
                   n = static_cast<int>(r.g() % 24);
                   so = static_cast<int>(r.g() % 5);
                   si = static_cast<int>(r.g() % 5);
                   esc = (r.g() & 1) ? 32767.0f : rf(m, 0);
                   for (int k = 0; k < 0x200; k += 4)
                       if (r.g() & 1) wf(m, 0x400 + k, r.uni(-1.5f, 1.5f));
               },
               [&](char* m) { o(m, m + 0x400, n, so, si, esc); return u64{0}; },
               [&](char* m) { nv_d4db40(m, m + 0x400, n, so, si, esc); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<V2>(ar.at(0x140eaca30));
        roda_g("eaca30", N, seed, false, nada,
               [&](char* m) { o(m, m + 0x100); return u64{0}; },
               [&](char* m) { nv_eaca30(m, m + 0x100); return u64{0}; });
    }
    {
        // obj @0, idx @0x100, tw @0x400, dados @0x800
        auto o = reinterpret_cast<V2>(ar.at(0x140d6b620));
        roda_g("d6b620", N / 4, seed, false,
               [](Rng& r, char* m) {
                   const int n = 8 << (r.g() % 4);
                   wd(m, 0, static_cast<u32>(n));
                   wp(m, 8, m + 0x400);
                   wp(m, 0x10, m + 0x100);
                   for (int k = 0; k < 64; k++)
                       wd(m, 0x100 + 4 * k, static_cast<u32>(r.g() % static_cast<u64>(n / 2 - 1)));
               },
               [&](char* m) { o(m, m + 0x800); return u64{0}; },
               [&](char* m) { nv_d6b620(m, m + 0x800); return u64{0}; });
    }
    {
        // out @0, tabela float @0x400, pos @0x800, passo @0x810
        int n = 0;
        auto s = [&](Rng& r, char*m) {
            n = static_cast<int>(r.g() % 13);
            wq(m, 0x800, (static_cast<u64>(r.g() % 8) << 32) | r.w());
            wq(m, 0x810, (static_cast<u64>(r.g() % 2) << 32) | r.w());
        };
        auto caso = [&](const char* nome, u64 va, void (*nv)(char*, int, const char*, char*, const char*)) {
            auto o = reinterpret_cast<FRS>(ar.at(va));
            roda_g(nome, N / 2, seed, false, s,
                   [&](char* m) { o(m, n, m + 0x400, m + 0x800, m + 0x810); return u64{0}; },
                   [&](char* m) { nv(m, n, m + 0x400, m + 0x800, m + 0x810); return u64{0}; });
        };
        caso("d446a0", 0x140d446a0, nv_d446a0);
        caso("d44850", 0x140d44850, nv_d44850);
        caso("d46250", 0x140d46250, nv_d46250);
    }
    {
        auto o = reinterpret_cast<FPC>(ar.at(0x140d45710));
        int n = 0, so = 0, si = 0;
        float esc = 0;
        roda_g("d45710", N / 4, seed, true,
               [&](Rng& r, char* m) {
                   n = static_cast<int>(r.g() % 24);
                   so = static_cast<int>(r.g() % 5);
                   si = static_cast<int>(r.g() % 5);
                   esc = (r.g() & 1) ? 32767.0f : rf(m, 0);
                   for (int k = 0; k < 0x200; k += 4)
                       if (r.g() & 1) wf(m, 0x400 + k, r.uni(-1.5f, 1.5f));
               },
               [&](char* m) { o(m, m + 0x400, n, so, si, esc); return u64{0}; },
               [&](char* m) { nv_d45710(m, m + 0x400, n, so, si, esc); return u64{0}; });
    }
    {
        auto o = reinterpret_cast<FBB>(ar.at(0x140e46ec0));
        roda_g("e46ec0", N, seed, false, nada,
               [&](char* m) { return end_de(o(m, m + 0x100, m + 0x200, m + 0x300)) - end_de(m); },
               [&](char* m) { return end_de(nv_e46ec0(m, m + 0x100, m + 0x200, m + 0x300)) - end_de(m); });
    }
    {
        using FF1 = float(MS*)(void*);
        auto o = reinterpret_cast<FF1>(ar.at(0x140e617b0));
        auto bits = [](float f) { return std::isnan(f) ? u64{0x7fc00000u} : u64{std::bit_cast<u32>(f)}; };
        roda_g("e617b0", N, seed, false,
               [](Rng& r, char* m) {
                   wp(m, 0x28, m + 0x100);
                   wd(m, 0x44, static_cast<u32>(static_cast<int>(r.g() % 24) - 2));
               },
               [&](char* m) { return bits(o(m)); },
               [&](char* m) { return bits(nv_e617b0(m)); });
    }
    {
        // pontos @0, listas @0x400 e @0x800
        using FDA = void(MS*)(void*, u64, u32, void*, void*, void*);
        auto o = reinterpret_cast<FDA>(ar.at(0x140da4150));
        u32 n = 0;
        u8 flag = 0;
        roda_g("da4150", N / 4, seed, true,
               [&](Rng& r, char* m) {
                   n = static_cast<u32>(r.g() % 11);
                   flag = static_cast<u8>(r.g() % 3 == 0);
                   for (int k = 0; k < 64; k += 2) ws(m, k, static_cast<short>(static_cast<int>(r.g() % 9) - 4));
                   for (int base : {0x400, 0x800}) {
                       const int c = static_cast<int>(r.g() % 5);
                       wd(m, base, static_cast<u32>(c));
                       int y = -5;
                       for (int k = 0; k < c; k++) {
                           y += 1 + static_cast<int>(r.g() % 2);
                           wd(m, base + 4 + 32 * k, static_cast<u32>(y));
                           wd(m, base + 8 + 32 * k, static_cast<u32>(static_cast<int>(r.g() % 17) - 8));
                       }
                   }
               },
               [&](char* m) { o(nullptr, flag, n, m, m + 0x400, m + 0x800); return u64{0}; },
               [&](char* m) { nv_da4150(flag, n, m, m + 0x400, m + 0x800); return u64{0}; });
    }
    {
        // ctx @0, faces @0x100 (0x80), arestas @0x440 (0x30), plano @0xe00
        auto o = reinterpret_cast<F4P>(ar.at(0x140e50af0));
        roda_g("e50af0", N / 4, seed, true,
               [](Rng& r, char* m) {
                   constexpr int kF = 5, kA = 3 * kF;
                   auto face = [m](int i) { return m + 0x100 + 0x80 * i; };
                   auto ar_ = [m](int i) { return m + 0x440 + 0x30 * i; };
                   wd(m, 0x420, 0);
                   wd(m, 0xc28, 0);
                   if (r.g() & 1)
                       for (int k = 0; k < 4; k++) wf(m, 0xc50 + 4 * k, -1.0e6f);
                   for (int i = 0; i < kF; i++) {
                       wp(face(i), 0, ar_(3 * i));
                       wd(face(i), 0x68, (i != 0 && r.g() % 8 == 0) ? 1 : 0);
                   }
                   for (int i = 0; i < kA; i++) {
                       wp(ar_(i), 8, face(i / 3));
                       wp(ar_(i), 0x18, ar_(i / 3 * 3 + (i + 1) % 3));
                       wp(ar_(i), 0x20, ar_(static_cast<int>(r.g() % kA)));
                   }
               },
               [&](char* m) { o(m, m + 0xe00, nullptr, m + 0x100); return u64{0}; },
               [&](char* m) { nv_e50af0(m, m + 0xe00, nullptr, m + 0x100); return u64{0}; });
    }
    {
        // consulta @0, melhor @0x40, nós @0x100 (0x40)
        auto o = reinterpret_cast<FBB>(ar.at(0x140eb4210));
        auto s = [](Rng& r, char* m) {
            constexpr int kN = 15;
            auto no = [m](int i) { return m + 0x100 + 0x40 * i; };
            if (r.g() & 1) wf(m, 0x40, 3.4e38f);
            for (int i = 0; i < kN; i++) {
                wq(no(i), 0x20, 0);
                wq(no(i), 0x28, 0);
                for (int c = 0; c < 2; c++) {
                    const int f = 2 * i + 1 + c;
                    if (f < kN && r.g() % 4 != 0) wp(no(i), 0x20 + 8 * c, no(f));
                    else if (r.g() % 8 == 0) wp(no(i), 0x20 + 8 * c, m);
                }
                // "filho == consulta" é pulado, nunca visitado
            }
        };
        auto rel = [](char* r, char* m) { return r ? end_de(r) - end_de(m) : u64{0}; };
        roda_g("eb4210", N / 4, seed, false, s,
               [&](char* m) { return rel(static_cast<char*>(o(nullptr, m + 0x100, m, m + 0x40)), m); },
               [&](char* m) { return rel(nv_eb4210(nullptr, m + 0x100, m, m + 0x40), m); });
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4BC float B: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}
