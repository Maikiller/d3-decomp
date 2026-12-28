// F4BC runner — TIER B ENCADEADO float, frente B2 (resto). Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-float-b2.csv.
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
//   uso: f4bc_float_b2_runner <exe> [N]
#include <immintrin.h>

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

// ---- harness local ----
// Original e reimpl rodam no MESMO buffer estático (restaurado entre as duas),
// p/ ponteiros armados pelo setup valerem nos 2 lados (roda() do header não serve).
// Comparação byte a byte; só tolera NaN x NaN em palavra float.
template <int K, class Setup, class Orig, class Nossa>
void roda_w(const char* nome, long N, u64 seed, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    alignas(16) static char w[K], ini[K], res[K];
    long casos = 0, difs = 0, nan_only = 0, verdade = 0;
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        if (i & 1) {  // metade mansa: floats finitos
            for (int k = 0; k < K; k += 4) {
                const float f = rng.uni(-4.0f, 4.0f);
                std::memcpy(w + k, &f, 4);
            }
        } else {
            for (int k = 0; k < K; k += kBuf) preenche(rng, w + k);
        }
        setup(rng, w);
        std::memcpy(ini, w, K);
        const u64 ro = o(w);
        std::memcpy(res, w, K);
        std::memcpy(w, ini, K);
        const u64 rn = nv(w);
        casos++;
        verdade += ro != 0;
        bool dif = ro != rn, nan = false;
        int onde = -1;
        if (std::memcmp(res, w, K) != 0) {
            for (int k = 0; k < K; k += 4) {
                if (std::memcmp(res + k, w + k, 4) == 0) continue;
                float fo, fn;
                std::memcpy(&fo, res + k, 4);
                std::memcpy(&fn, w + k, 4);
                if (std::isnan(fo) && std::isnan(fn)) { nan = true; continue; }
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
    std::printf("%-12s casos=%ld difs=%ld nan_only=%ld ret!=0:%ld %s\n", nome, casos, difs,
                nan_only, verdade, difs == 0 ? "OK" : "XX");
}

// ---- helpers ----
inline float rf(const char* p, std::int64_t off) { float v; std::memcpy(&v, p + off, 4); return v; }
inline void wf(char* p, std::int64_t off, float v) { std::memcpy(p + off, &v, 4); }
inline u32 rd(const char* p, int off) { u32 v; std::memcpy(&v, p + off, 4); return v; }
inline void wd(char* p, int off, u32 v) { std::memcpy(p + off, &v, 4); }
inline char* rp(const char* p, int off) { return reinterpret_cast<char*>(rq(p, off)); }
inline __m128 ld(const char* p) { return _mm_loadu_ps(reinterpret_cast<const float*>(p)); }
inline void st(char* p, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(p), v); }
inline void _mm_store_ss_u(char* p, __m128 v) { _mm_store_ss(reinterpret_cast<float*>(p), v); }
inline __m128 k4(u32 a, u32 b, u32 c, u32 d) {
    return _mm_castsi128_ps(_mm_setr_epi32(static_cast<int>(a), static_cast<int>(b),
                                           static_cast<int>(c), static_cast<int>(d)));
}
inline float kf(u32 a) { return std::bit_cast<float>(a); }
inline float fmul(float a, float b) { return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fadd(float a, float b) { return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fsub(float a, float b) { return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fdiv(float a, float b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float fneg(float a) { return std::bit_cast<float>(std::bit_cast<u32>(a) ^ 0x80000000u); }

// ---- reimpls portáveis ----

struct V3 { float x, y, z; };
inline V3 v3(const char* p) { return {rf(p, 0), rf(p, 4), rf(p, 8)}; }
inline V3 vsub(V3 a, V3 b) { return {fsub(a.x, b.x), fsub(a.y, b.y), fsub(a.z, b.z)}; }
inline V3 vmul(V3 a, V3 b) { return {fmul(a.x, b.x), fmul(a.y, b.y), fmul(a.z, b.z)}; }
inline V3 vneg(V3 a) { return {fsub(0.0f, a.x), fsub(0.0f, a.y), fsub(0.0f, a.z)}; }
inline float hsum(V3 a) { return fadd(fadd(a.y, a.x), a.z); }
// linhas da matriz 3x4 em obj+0 / +0x10 / +0x20
inline V3 transforma(const char* m, V3 d) {
    auto c = [&](int k) {
        return fadd(fadd(fmul(d.x, rf(m, k)), fmul(d.y, rf(m, 0x10 + k))), fmul(d.z, rf(m, 0x20 + k)));
    };
    return {c(0), c(4), c(8)};
}
// teste de arco (Gauss map) comum a e7c0f0 / e82b90
inline bool arco_cruza(V3 n1, V3 n2, V3 ea, V3 na, V3 nb, V3 d) {
    const float dn1 = hsum(vmul(n1, ea));
    const float dn2 = hsum(vmul(n2, ea));
    const V3 p3 = vmul(vneg(na), d);
    const V3 p1 = vmul(vneg(nb), d);
    if (0.0f <= fmul(dn2, dn1)) return false;
    const float s4 = hsum(p1);
    if (0.0f <= fmul(hsum(p3), s4)) return false;
    return !(fmul(s4, dn1) <= 0.0f);
}
struct Meia { const char* he; const char* verts; const char* normais; };
inline const char* vert(const char* base, u32 i) { return base + static_cast<u64>(i) * 16; }
inline u32 by(const char* p, std::int64_t off) { return static_cast<u8>(p[off]); }
// normais adjacentes e aresta (espaço local) da meia-aresta `i` da malha `m`
inline void aresta(const char* m, std::int64_t i, V3& n1, V3& n2, V3& d) {
    const char* he = rp(m, 0x38) + i * 4;
    const char* nrm = rp(m, 0x28);
    n1 = v3(vert(nrm, by(he, 2)));
    n2 = v3(vert(nrm, by(he, 6)));
    const std::int64_t viz = static_cast<signed char>(he[0]);
    const char* vs = rp(m, 0x20);
    d = vsub(v3(vert(vs, by(he, viz * 4 + 1))), v3(vert(vs, by(he, 1))));
}

// 0x140e7c0f0: aresta do triângulo (obj+0x80) x aresta da malha (obj+0x88).
int nv_e7c0f0(const char* obj, const char* idx) {
    const char* mb = rp(obj, 0x88);
    const std::int32_t ib = static_cast<std::int32_t>(rd(idx, 4));
    const std::int32_t ia = static_cast<std::int32_t>(rd(idx, 0));
    V3 n1, n2, dl;
    aresta(mb, ib, n1, n2, dl);
    const char* tri = rp(obj, 0x80);
    const std::int32_t prox = static_cast<std::int32_t>(static_cast<u32>(ia) + 1u) % 3;
    const std::int64_t ia64 = ia;
    const V3 d = transforma(obj, dl);
    const V3 ea = vsub(v3(tri + static_cast<std::int64_t>(prox) * 16), v3(tri + ia64 * 16));
    return arco_cruza(transforma(obj, n1), transforma(obj, n2), ea, v3(tri + 0x30),
                      v3(tri + (ia64 + 4) * 16), d);
}

// 0x140e82b90: aresta da malha A (obj+0x80) x aresta da malha B (obj+0x88).
int nv_e82b90(const char* obj, const char* idx) {
    const char* ma = rp(obj, 0x80);
    const std::int32_t ia = static_cast<std::int32_t>(rd(idx, 0));
    const std::int32_t ib = static_cast<std::int32_t>(rd(idx, 4));
    V3 n1, n2, dl;
    aresta(rp(obj, 0x88), ib, n1, n2, dl);
    V3 na, nb, ea;
    aresta(ma, ia, na, nb, ea);
    return arco_cruza(transforma(obj, n1), transforma(obj, n2), ea, na, nb, transforma(obj, dl));
}

// ---- mixers ----

// 6 canais: entrada intercalada (6 por quadro), ganhos a cada 0x84 bytes.
// bloco de 4 quadros = 6 vetores com o padrão a,b,c,a,b,c.
void nv_d458b0(const char* in, char* out, u32 n, const char* g, u32 sobrescreve) {
    const float g0 = rf(g, 0), g1 = rf(g, 0x84), g2 = rf(g, 0x108), g3 = rf(g, 0x18c),
                g4 = rf(g, 0x210), g5 = rf(g, 0x294);
    const __m128 pat[3] = {_mm_setr_ps(g0, g1, g2, g3), _mm_setr_ps(g4, g5, g0, g1),
                           _mm_setr_ps(g2, g3, g4, g5)};
    u32 blocos = n >> 2;
    for (; blocos != 0; blocos--, in += 0x60, out += 0x60)
        for (int k = 0; k < 6; k++) {
            __m128 v = _mm_mul_ps(pat[k % 3], ld(in + 16 * k));
            if (!sobrescreve) v = _mm_add_ps(v, ld(out + 16 * k));
            st(out + 16 * k, v);
        }
    for (u32 r = n & 3; r != 0; r--, in += 0x18, out += 0x18) {
        __m128 a = _mm_mul_ps(ld(in), pat[0]);
        __m128 b = _mm_mul_ps(ld(in + 16), pat[1]);
        if (!sobrescreve) {
            b = _mm_add_ps(b, ld(out + 16));
            a = _mm_add_ps(a, ld(out));
        }
        st(out, a);
        _mm_storel_pi(reinterpret_cast<__m64*>(out + 16), b);
    }
}

// mono -> 6 canais, ganhos a cada 0x80 bytes.
void nv_d45b60(const char* in, char* out, u32 n, const char* g, u32 sobrescreve) {
    const float g0 = rf(g, 0), g1 = rf(g, 0x80), g2 = rf(g, 0x100), g3 = rf(g, 0x180),
                g4 = rf(g, 0x200), g5 = rf(g, 0x280);
    const __m128 a = _mm_setr_ps(g0, g1, g2, g3), b = _mm_setr_ps(g4, g5, g0, g1),
                 c = _mm_setr_ps(g2, g3, g4, g5);
    u32 blocos = n >> 2;
    for (; blocos != 0; blocos--, in += 16, out += 0x60) {
        const __m128 s = ld(in);
        __m128 v[6] = {_mm_mul_ps(_mm_shuffle_ps(s, s, 0x00), a),
                       _mm_mul_ps(_mm_shuffle_ps(s, s, 0x50), b),
                       _mm_mul_ps(_mm_shuffle_ps(s, s, 0x55), c),
                       _mm_mul_ps(_mm_shuffle_ps(s, s, 0xaa), a),
                       _mm_mul_ps(_mm_shuffle_ps(s, s, 0xfa), b),
                       _mm_mul_ps(_mm_shuffle_ps(s, s, 0xff), c)};
        for (int k = 0; k < 6; k++) {
            if (!sobrescreve) v[k] = _mm_add_ps(v[k], ld(out + 16 * k));
            st(out + 16 * k, v[k]);
        }
    }
    for (u32 r = n & 3; r != 0; r--, in += 4, out += 0x18) {
        const __m128 s = _mm_set1_ps(rf(in, 0));
        __m128 x = _mm_mul_ps(s, a), y = _mm_mul_ps(s, b);
        if (!sobrescreve) {
            y = _mm_add_ps(y, ld(out + 16));
            x = _mm_add_ps(x, ld(out));
        }
        st(out, x);
        _mm_storel_pi(reinterpret_cast<__m64*>(out + 16), y);
    }
}

// mono -> 8 canais, ganhos a cada 0x80 bytes.
void nv_d45d80(const char* in, char* out, u32 n, const char* g, u32 sobrescreve) {
    const __m128 a = _mm_setr_ps(rf(g, 0), rf(g, 0x80), rf(g, 0x100), rf(g, 0x180));
    const __m128 b = _mm_setr_ps(rf(g, 0x200), rf(g, 0x280), rf(g, 0x300), rf(g, 0x380));
    u32 blocos = n >> 2;
    for (; blocos != 0; blocos--, in += 16, out += 0x80) {
        const __m128 s = ld(in);
        const __m128 q[4] = {_mm_shuffle_ps(s, s, 0x00), _mm_shuffle_ps(s, s, 0x55),
                             _mm_shuffle_ps(s, s, 0xaa), _mm_shuffle_ps(s, s, 0xff)};
        __m128 v[8];
        for (int f = 0; f < 4; f++) {
            v[2 * f] = _mm_mul_ps(q[f], a);
            v[2 * f + 1] = _mm_mul_ps(q[f], b);
        }
        for (int k = 0; k < 8; k++) {
            if (!sobrescreve) v[k] = _mm_add_ps(v[k], ld(out + 16 * k));
            st(out + 16 * k, v[k]);
        }
    }
    for (u32 r = n & 3; r != 0; r--, in += 4, out += 0x20) {
        const __m128 s = _mm_set1_ps(rf(in, 0));
        __m128 x = _mm_mul_ps(s, a), y = _mm_mul_ps(s, b);
        if (!sobrescreve) {
            x = _mm_add_ps(x, ld(out));
            y = _mm_add_ps(y, ld(out + 16));
        }
        st(out, x);
        st(out + 16, y);
    }
}

// ---- reamostragem linear, posição 32.32 ----

template <class T>
float amostra_lerp(const char* src, u64 pos, float escala) {
    const float frac = fmul(static_cast<float>(static_cast<u32>(pos)), kf(0x2f800000u));
    const u32 i = static_cast<u32>(pos >> 32);
    T s0, s1;
    std::memcpy(&s0, src + static_cast<u64>(i) * sizeof(T), sizeof(T));
    std::memcpy(&s1, src + static_cast<u64>(i + 1u) * sizeof(T), sizeof(T));
    const float a = fmul(fmul(static_cast<float>(s0), escala), fsub(1.0f, frac));
    const float b = fmul(fmul(static_cast<float>(s1), escala), frac);
    return fadd(a, b);
}
template <class T>
void reamostra(char* out, int n, const char* src, char* pos, const char* passo, float escala) {
    for (int g = n >> 2; g != 0; g--, out += 16) {
        float v[4];
        for (int k = 0; k < 4; k++) {
            const u64 p = rq(pos, 0);
            const u64 prox = p + rq(passo, 0);
            v[k] = amostra_lerp<T>(src, p, escala);
            wq(pos, 0, prox);
        }
        for (int k = 0; k < 4; k++) wf(out, 4 * k, v[k]);
    }
    for (int r = n & 3; r != 0; r--, out += 4) {
        wf(out, 0, amostra_lerp<T>(src, rq(pos, 0), escala));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}
// 0x140d44a10: fonte s16.
void nv_d44a10(char* out, int n, const char* src, char* pos, const char* passo) {
    reamostra<std::int16_t>(out, n, src, pos, passo, kf(0x38000000u));
}
// 0x140d45090: fonte s8.
void nv_d45090(char* out, int n, const char* src, char* pos, const char* passo) {
    reamostra<signed char>(out, n, src, pos, passo, kf(0x3c000000u));
}

// 0x140d46530: s16 estéreo -> mono por lerp entre os canais, 4 por vez.
void nv_d46530(char* out, int n, const char* src, char* pos, const char* passo) {
    const u64 s = rq(passo, 0);
    const u64 p0 = rq(pos, 0);
    u64 p[4] = {p0, p0 + s, p0 + 2 * s, p0 + 3 * s};
    auto am = [&](std::int64_t i) {
        std::int16_t v;
        std::memcpy(&v, src + i * 2, 2);
        return static_cast<float>(v);
    };
    int feito = 0;
    if (n - 3 > 0) {
        const u32 it = (static_cast<u32>(n - 4) >> 2) + 1;
        feito = static_cast<int>(it * 4);
        for (u32 k = 0; k < it; k++, out += 16) {
            alignas(16) float a[4], b[4], fr[4];
            for (int j = 0; j < 4; j++) {
                fr[j] = static_cast<float>(static_cast<std::int32_t>(static_cast<u32>(p[j]) >> 1));
                const std::int64_t i = static_cast<std::int32_t>(p[j] >> 32);
                a[j] = am(i);
                b[j] = am(i + 1);
                p[j] += 4 * s;
            }
            const __m128 frac = _mm_mul_ps(_mm_load_ps(fr), _mm_set1_ps(kf(0x30000000u)));
            const __m128 esc = _mm_set1_ps(kf(0x38000000u));
            __m128 r = _mm_mul_ps(_mm_load_ps(b), esc);
            __m128 q = _mm_mul_ps(_mm_load_ps(a), esc);
            r = _mm_mul_ps(r, frac);
            q = _mm_mul_ps(q, _mm_sub_ps(_mm_set1_ps(1.0f), frac));
            st(out, _mm_add_ps(r, q));
        }
    }
    wq(pos, 0, p[0]);
    for (int r = n - feito; r != 0; r--, out += 4) {
        const float frac = fmul(static_cast<float>(rd(pos, 0) >> 1), kf(0x30000000u));
        const u32 i = rd(pos, 4);
        const float a = fmul(fmul(am(i), kf(0x38000000u)), fsub(1.0f, frac));
        const float b = fmul(fmul(am(static_cast<u32>(i + 1u)), kf(0x38000000u)), frac);
        wf(out, 0, fadd(a, b));
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// 0x140d467d0: s16 estéreo -> estéreo, lerp entre quadros, 2 quadros por vez.
void nv_d467d0(char* out, int n, const char* src, char* pos, const char* passo) {
    const u64 s = rq(passo, 0);
    u64 p[2] = {rq(pos, 0), rq(pos, 0) + s};
    auto am = [&](std::int64_t i) {
        std::int16_t v;
        std::memcpy(&v, src + i * 2, 2);
        return static_cast<float>(v);
    };
    int feito = 0;
    if (n - 1 > 0) {
        const u32 it = (static_cast<u32>(n - 2) >> 1) + 1;
        feito = static_cast<int>(it * 2);
        for (u32 k = 0; k < it; k++, out += 16) {
            alignas(16) float a[4], b[4], fr[4];
            for (int j = 0; j < 2; j++) {
                const float f = static_cast<float>(static_cast<std::int32_t>(static_cast<u32>(p[j]) >> 1));
                const std::int64_t i = static_cast<std::int32_t>(static_cast<u32>(p[j] >> 32) * 2u);
                for (int c = 0; c < 2; c++) {
                    fr[2 * j + c] = f;
                    a[2 * j + c] = am(i + c);
                    b[2 * j + c] = am(i + 2 + c);
                }
                p[j] += 2 * s;
            }
            const __m128 frac = _mm_mul_ps(_mm_load_ps(fr), _mm_set1_ps(kf(0x30000000u)));
            const __m128 esc = _mm_set1_ps(kf(0x38000000u));
            __m128 r = _mm_mul_ps(_mm_load_ps(b), esc);
            __m128 q = _mm_mul_ps(_mm_load_ps(a), esc);
            r = _mm_mul_ps(r, frac);
            q = _mm_mul_ps(q, _mm_sub_ps(_mm_set1_ps(1.0f), frac));
            st(out, _mm_add_ps(r, q));
        }
    }
    wq(pos, 0, p[0]);
    for (int r = n - feito; r != 0; r--, out += 8) {
        const float frac = fmul(static_cast<float>(rd(pos, 0) >> 1), kf(0x30000000u));
        const float inv = fsub(1.0f, frac);
        const u32 i = rd(pos, 4) * 2u;
        auto s16 = [&](u32 k) { return fmul(am(static_cast<u32>(i + k)), kf(0x38000000u)); };
        const float rn = fmul(s16(3), frac), l0 = s16(0);
        const float rc = fmul(s16(1), inv), ln = fmul(s16(2), frac);
        const float dir = fadd(rn, rc);
        wf(out, 0, fadd(ln, fmul(l0, inv)));
        wf(out, 4, dir);
        wq(pos, 0, rq(pos, 0) + rq(passo, 0));
    }
}

// ---- FFT/DCT pós-rotação ----

// 0x140d4a470: in -> out (n amostras), tw = fatores iniciais.
void nv_d4a470(const char* in, char* out, const char* tw, int n) {
    const __m128 k9 = k4(0xbf800000u, 0, 0x3f800000u, 0);
    const __m128 k10 = k4(0xbf000000u, 0xbf000000u, 0x3f000000u, 0x3f000000u);
    const __m128 k11 = k4(0, 0x80000000u, 0, 0x80000000u);
    const __m128 k12 = k4(0x80000000u, 0, 0x80000000u, 0);
    const int meia = n / 2;
    const std::int64_t cauda = static_cast<std::int32_t>(static_cast<u32>(meia) * 2u - 4u);
    __m128 x7 = ld(in + cauda * 4);
    auto borboleta = [&](__m128 t, __m128 x2, __m128 x3) {
        const __m128 lo = _mm_mul_ps(_mm_add_ps(_mm_shuffle_ps(t, t, 0x44), k9), k10);
        const __m128 hi = _mm_mul_ps(_mm_add_ps(_mm_shuffle_ps(t, t, 0xee), k9), k10);
        const __m128 c = _mm_xor_ps(_mm_shuffle_ps(x2, x2, 0xf5), k11);
        const __m128 a = _mm_mul_ps(c, _mm_shuffle_ps(lo, hi, 0xbb));
        const __m128 b = _mm_mul_ps(_mm_shuffle_ps(lo, hi, 0xee), _mm_shuffle_ps(x2, x2, 0xa0));
        const __m128 d = _mm_mul_ps(_mm_xor_ps(_mm_shuffle_ps(x3, x3, 0xb1), k12),
                                    _mm_shuffle_ps(lo, hi, 0x55));
        const __m128 e = _mm_mul_ps(_mm_shuffle_ps(lo, hi, 0x00), x3);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(a, b), d), e);
    };
    __m128 x8;
    {
        const __m128 x5 = ld(in);
        x8 = borboleta(ld(tw), _mm_shuffle_ps(x5, x7, 0xe4), x5);
        st(out, x8);
    }
    if (meia > 2) {
        const u64 voltas = (static_cast<u64>(static_cast<std::int64_t>(meia) - 3) >> 1) + 1;
        const char* espelho = in + 8 * static_cast<std::int64_t>(meia) - 32;
        char* fim = out + static_cast<std::int64_t>(n - 2) * 8;
        std::int64_t off = 16;
        for (u64 k = 0; k < voltas; k++, off += 16, fim -= 16, espelho -= 16) {
            const __m128 t = ld(tw + off);
            const __m128 x3 = ld(in + off);
            const __m128 x2 = _mm_shuffle_ps(x7, ld(espelho), 0xe4);
            x7 = ld(espelho);
            const __m128 x4 = borboleta(t, x2, x3);
            st(out + off, x4);
            const __m128 x0 = _mm_xor_ps(_mm_shuffle_ps(x4, x8, 0xe4), k11);
            x8 = x4;
            st(fim, x0);
        }
    }
    const float x0 = fsub(rf(in, 0), rf(in, 4));
    const std::int64_t m2 = static_cast<std::int32_t>(static_cast<u32>(meia) * 2u);
    const u32 guarda = rd(out + m2 * 4 - 8, 0);
    wf(out, m2 * 4, x0);
    wf(out, m2 * 4 + 12, fneg(rf(out, m2 * 4 - 4)));
    wd(out + m2 * 4 + 4, 0, 0);
    wd(out + m2 * 4 + 8, 0, guarda);
}

// 0x140d68190: passo de pós-processamento de FFT com permutação por tabela.
// in = fatores (lidos em in+4n e in+4(n+n/4)), idx = 4 offsets (bytes) por volta.
void nv_d68190(const char* in, const char* idx, int n32, const char* tab, char* out) {
    const std::int64_t n = n32, q = n >> 2, meia = n >> 1;
    const __m128 kA = k4(0x80000000u, 0, 0x80000000u, 0);
    const __m128 kB = k4(0, 0x80000000u, 0, 0x80000000u);
    const __m128 k05 = _mm_set1_ps(0.5f);
    std::int64_t k = 0;
    do {
        const char* ix = idx + 16 * k;
        const __m128 a = ld(tab + static_cast<std::int32_t>(rd(ix, 0)));
        const __m128 b = ld(tab + static_cast<std::int32_t>(rd(ix, 4)));
        const __m128 c = ld(tab + static_cast<std::int32_t>(rd(ix, 8)));
        const __m128 d = ld(tab + static_cast<std::int32_t>(rd(ix, 12)));
        const __m128 ac = _mm_shuffle_ps(a, c, 0xbb);
        const __m128 ca = _mm_xor_ps(_mm_shuffle_ps(c, a, 0x11), kA);
        const __m128 bd = _mm_xor_ps(_mm_shuffle_ps(b, d, 0x11), kA);
        const __m128 db = _mm_shuffle_ps(d, b, 0xbb);
        const __m128 s0 = _mm_add_ps(bd, ac);
        const __m128 d0 = _mm_mul_ps(_mm_sub_ps(ac, bd), k05);
        const __m128 w1 = ld(in + 4 * n + 16 * k);
        const __m128 p0 = _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(s0, s0, 0xf5), w1),
            _mm_mul_ps(_mm_shuffle_ps(s0, s0, 0xa0), _mm_xor_ps(_mm_shuffle_ps(w1, w1, 0xb1), kB)));
        const __m128 w2 = ld(in + 4 * (n + q) - 16 * (k + 1));
        const __m128 s1 = _mm_add_ps(ca, db);
        const __m128 d1 = _mm_mul_ps(_mm_sub_ps(db, ca), k05);
        const __m128 p1 = _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(s1, s1, 0xf5), w2),
            _mm_mul_ps(_mm_shuffle_ps(s1, s1, 0xa0), _mm_xor_ps(_mm_shuffle_ps(w2, w2, 0xb1), kB)));
        const __m128 r0 = _mm_add_ps(d0, p0);
        const __m128 r1 = _mm_xor_ps(
            _mm_sub_ps(_mm_shuffle_ps(d0, d0, 0x4e), _mm_shuffle_ps(p0, p0, 0x4e)), kB);
        const __m128 r2 = _mm_add_ps(d1, p1);
        const __m128 r3 = _mm_xor_ps(
            _mm_sub_ps(_mm_shuffle_ps(d1, d1, 0x4e), _mm_shuffle_ps(p1, p1, 0x4e)), kB);
        st(out + 16 * k, r0);
        st(out + 4 * meia - 16 * (k + 1), r1);
        st(out + 4 * q - 16 * (k + 1), r2);
        st(out + 4 * q + 16 * k, r3);
        k++;
    } while (32 * k < 4 * q);
}

// ---- raio x triângulo (Möller–Trumbore) ----

struct Tri { V3 v0, e1, e2; };
inline Tri tri_de(const char* t) {
    const V3 v0 = v3(t);
    return {v0, vsub(v3(t + 12), v0), vsub(v3(t + 24), v0)};
}
inline V3 cruz(V3 a, V3 b) {  // a x b
    return {fsub(fmul(a.y, b.z), fmul(a.z, b.y)), fsub(fmul(a.z, b.x), fmul(a.x, b.z)),
            fsub(fmul(a.x, b.y), fmul(a.y, b.x))};
}
// P = d x e2 (ordem dos operandos do disasm: e2.comp * d.comp)
inline V3 pvec(V3 d, V3 e2) {
    return {fsub(fmul(e2.z, d.y), fmul(e2.y, d.z)), fsub(fmul(e2.x, d.z), fmul(e2.z, d.x)),
            fsub(fmul(e2.y, d.x), fmul(e2.x, d.y))};
}
inline float det_de(V3 P, V3 e1) { return fadd(fadd(fmul(P.y, e1.y), fmul(P.x, e1.x)), fmul(P.z, e1.z)); }
inline float dot_dir(V3 q, V3 d) { return fadd(fadd(fmul(q.x, d.x), fmul(q.y, d.y)), fmul(q.z, d.z)); }
inline float tvt(V3 T, V3 P) { return fadd(fadd(fmul(T.y, P.y), fmul(T.x, P.x)), fmul(T.z, P.z)); }
const float k_1e4 = std::bit_cast<float>(u32{0x38d1b717u});  // 0x14120b96c

// 0x140eaf460: duas faces; grava u e v.
int nv_eaf460(const char* ray, const char* t3, char* u_out, char* v_out) {
    const Tri t = tri_de(t3);
    const V3 d = v3(ray + 12);
    const V3 P = pvec(d, t.e2);
    const float det = det_de(P, t.e1);
    const float mod = std::bit_cast<float>(std::bit_cast<u32>(det) & 0x7fffffffu);
    if (!(mod >= kf(0x358637bdu))) return 0;
    const V3 T = vsub(v3(ray), t.v0);
    const float inv = fdiv(1.0f, det);
    const float u = fmul(tvt(T, P), inv);
    wf(u_out, 0, u);
    if (!(u >= fneg(k_1e4))) return 0;
    if (u > fadd(k_1e4, 1.0f)) return 0;
    const V3 Q = cruz(T, t.e1);
    const float v = fmul(dot_dir(Q, v3(ray + 12)), inv);
    wf(v_out, 0, v);
    if (!(v >= fneg(k_1e4))) return 0;
    if (fadd(v, rf(u_out, 0)) > fadd(k_1e4, 1.0f)) return 0;
    const float tt = fmul(fadd(fadd(fmul(Q.x, t.e2.x), fmul(Q.y, t.e2.y)), fmul(Q.z, t.e2.z)), inv);
    return tt > fneg(k_1e4);
}

// 0x140eaf6f0: duas faces; grava t.
int nv_eaf6f0(const char* ray, const char* t3, char* t_out) {
    const Tri t = tri_de(t3);
    const V3 d = v3(ray + 12);
    const V3 P = pvec(d, t.e2);
    const float det = det_de(P, t.e1);
    const float mod = std::bit_cast<float>(std::bit_cast<u32>(det) & 0x7fffffffu);
    if (!(mod >= k_1e4)) return 0;
    const V3 T = vsub(v3(ray), t.v0);
    const float inv = fdiv(1.0f, det);
    const float u = fmul(tvt(T, P), inv);
    if (!(u >= fneg(k_1e4))) return 0;
    const float lim = fadd(k_1e4, 1.0f);
    if (u > lim) return 0;
    const V3 Q = cruz(T, t.e1);
    const float v = fmul(dot_dir(Q, d), inv);
    if (!(v >= fneg(k_1e4))) return 0;
    if (fadd(v, u) > lim) return 0;
    const float tt = fmul(fadd(fadd(fmul(Q.y, t.e2.y), fmul(Q.x, t.e2.x)), fmul(Q.z, t.e2.z)), inv);
    wf(t_out, 0, tt);
    return tt > fneg(k_1e4);
}

// 0x140eaf980: só face frontal; grava t (normalizado só quando acerta).
int nv_eaf980(const char* ray, const char* t3, char* t_out) {
    const Tri t = tri_de(t3);
    const V3 d = v3(ray + 12);
    const V3 P = pvec(d, t.e2);
    const float det = det_de(P, t.e1);
    if (!(det >= k_1e4)) return 0;
    const V3 T = vsub(v3(ray), t.v0);
    const float u = tvt(T, P);
    if (!(u >= fneg(k_1e4))) return 0;
    const float lim = fmul(det, kf(0x3f800347u));  // 0x14120b970
    if (u > lim) return 0;
    const V3 Q = cruz(T, t.e1);
    const float v = dot_dir(Q, d);
    if (!(v >= fneg(k_1e4))) return 0;
    if (fadd(v, u) > lim) return 0;
    const float tt = fadd(fadd(fmul(Q.y, t.e2.y), fmul(Q.x, t.e2.x)), fmul(Q.z, t.e2.z));
    wf(t_out, 0, tt);
    if (!(tt > fneg(k_1e4))) return 0;
    wf(t_out, 0, fdiv(tt, det));
    return 1;
}

// ---- kernels retos (transliteração do fluxo de dados, na ordem do disasm) ----

// 0x140d4a810: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_d4a810(char* a0) {
    const __m128 v1 = ld(reinterpret_cast<char*>(end_de(a0)));
    const __m128 v2 = ld(reinterpret_cast<char*>(end_de(a0) + 32));
    const __m128 v3 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v4 = ld(reinterpret_cast<char*>(end_de(a0) + 48));
    const __m128 v5 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v6 = _mm_shuffle_ps(v1, v1, 0xee);
    const __m128 v7 = _mm_shuffle_ps(v1, v1, 0x44);
    const __m128 v8 = ld(reinterpret_cast<char*>(end_de(a0) + 16));
    const __m128 v9 = ld(reinterpret_cast<char*>(end_de(a0) + 80));
    const __m128 v10 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v11 = _mm_shuffle_ps(v4, v4, 0xee);
    const __m128 v12 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v13 = _mm_shuffle_ps(v2, v2, 0xee);
    const __m128 v14 = _mm_xor_ps(v6, v12);
    const __m128 v15 = _mm_add_ps(v14, v7);
    const __m128 v16 = _mm_shuffle_ps(v2, v2, 0x44);
    const __m128 v17 = _mm_shuffle_ps(v8, v8, 0xee);
    const __m128 v18 = _mm_shuffle_ps(v8, v8, 0x44);
    const __m128 v19 = _mm_xor_ps(v13, v12);
    const __m128 v20 = _mm_add_ps(v17, v18);
    const __m128 v21 = _mm_shuffle_ps(v4, v4, 0x44);
    const __m128 v22 = _mm_add_ps(v19, v16);
    const __m128 v23 = _mm_xor_ps(v11, v12);
    const __m128 v24 = _mm_add_ps(v23, v21);
    const __m128 v25 = _mm_shuffle_ps(v3, v3, 0xee);
    const __m128 v26 = _mm_shuffle_ps(v15, v15, 0x44);
    const __m128 v27 = _mm_xor_ps(v25, v12);
    const __m128 v28 = _mm_shuffle_ps(v3, v3, 0x44);
    const __m128 v29 = _mm_xor_ps(v20, v12);
    const __m128 v30 = _mm_add_ps(v29, v26);
    const __m128 v31 = _mm_shuffle_ps(v15, v15, 0xee);
    const __m128 v32 = _mm_add_ps(v27, v28);
    const __m128 v33 = _mm_shuffle_ps(v8, v8, 0x4e);
    const __m128 v34 = _mm_sub_ps(v33, v8);
    const __m128 v35 = _mm_shuffle_ps(v5, v5, 0xee);
    const __m128 v36 = _mm_shuffle_ps(v5, v5, 0x44);
    const __m128 v37 = _mm_shuffle_ps(v9, v9, 0xee);
    const __m128 v38 = _mm_xor_ps(v35, v12);
    const __m128 v39 = _mm_add_ps(v38, v36);
    const __m128 v40 = _mm_shuffle_ps(v34, v34, 0x39);
    const __m128 v41 = _mm_add_ps(v40, v31);
    const __m128 v42 = _mm_shuffle_ps(v30, v41, 0x44);
    const __m128 v43 = _mm_shuffle_ps(v30, v41, 0xee);
    const __m128 v44 = _mm_shuffle_ps(v9, v9, 0x44);
    const __m128 v45 = _mm_add_ps(v37, v44);
    const __m128 v46 = _mm_shuffle_ps(v32, v32, 0x44);
    const __m128 v47 = _mm_shuffle_ps(v32, v32, 0xee);
    const __m128 v48 = _mm_xor_ps(v45, v12);
    const __m128 v49 = _mm_add_ps(v48, v46);
    const __m128 v50 = _mm_shuffle_ps(v9, v9, 0x4e);
    const __m128 v51 = _mm_sub_ps(v50, v9);
    const __m128 v52 = _mm_shuffle_ps(v51, v51, 0x39);
    const __m128 v53 = _mm_add_ps(v52, v47);
    const __m128 v54 = _mm_shuffle_ps(v49, v53, 0xee);
    const __m128 v55 = _mm_shuffle_ps(v49, v53, 0x44);
    const __m128 v56 = _mm_shuffle_ps(v10, v10, 0xee);
    const __m128 v57 = _mm_shuffle_ps(v10, v10, 0x44);
    const __m128 v58 = _mm_add_ps(v56, v57);
    const __m128 v59 = _mm_shuffle_ps(v22, v24, 0xee);
    const __m128 v60 = k4(0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u);
    const __m128 v61 = _mm_mul_ps(v59, v60);
    const __m128 v62 = _mm_shuffle_ps(v39, v39, 0x44);
    const __m128 v63 = _mm_shuffle_ps(v24, v22, 0x44);
    const __m128 v64 = _mm_xor_ps(v58, v12);
    const __m128 v65 = _mm_shuffle_ps(v39, v39, 0xee);
    const __m128 v66 = _mm_add_ps(v64, v62);
    const __m128 v67 = _mm_shuffle_ps(v24, v24, 0x44);
    const __m128 v68 = _mm_shuffle_ps(v10, v10, 0x4e);
    const __m128 v69 = _mm_sub_ps(v68, v10);
    const __m128 v70 = _mm_shuffle_ps(v69, v69, 0x39);
    const __m128 v71 = _mm_add_ps(v70, v65);
    const __m128 v72 = _mm_shuffle_ps(v66, v71, 0x44);
    const __m128 v73 = _mm_shuffle_ps(v66, v71, 0xee);
    const __m128 v74 = _mm_shuffle_ps(v22, v22, 0x44);
    const __m128 v75 = _mm_add_ps(v67, v74);
    const __m128 v76 = _mm_shuffle_ps(v42, v42, 0x44);
    const __m128 v77 = _mm_shuffle_ps(v42, v42, 0xee);
    const __m128 v78 = _mm_xor_ps(v75, v12);
    const __m128 v79 = _mm_add_ps(v78, v76);
    const __m128 v80 = _mm_shuffle_ps(v22, v24, 0x44);
    const __m128 v81 = _mm_sub_ps(v63, v80);
    const __m128 v82 = _mm_shuffle_ps(v22, v24, 0xbb);
    const __m128 v83 = k4(0xbf3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0xbf3504f3u);
    const __m128 v84 = _mm_mul_ps(v82, v83);
    const __m128 v85 = _mm_shuffle_ps(v43, v43, 0x44);
    const __m128 v86 = _mm_shuffle_ps(v43, v43, 0xee);
    const __m128 v87 = _mm_shuffle_ps(v81, v81, 0x39);
    const __m128 v88 = _mm_add_ps(v87, v85);
    const __m128 v89 = _mm_add_ps(v61, v84);
    const __m128 v90 = _mm_shuffle_ps(v72, v55, 0x44);
    const __m128 v91 = _mm_shuffle_ps(v89, v89, 0x44);
    const __m128 v92 = _mm_shuffle_ps(v89, v89, 0xee);
    const __m128 v93 = _mm_add_ps(v92, v91);
    const __m128 v94 = _mm_shuffle_ps(v89, v89, 0x93);
    const __m128 v95 = _mm_shuffle_ps(v89, v89, 0x39);
    const __m128 v96 = _mm_sub_ps(v94, v95);
    const __m128 v97 = _mm_xor_ps(v93, v12);
    const __m128 v98 = _mm_add_ps(v97, v77);
    const __m128 v99 = _mm_shuffle_ps(v72, v72, 0x44);
    const __m128 v100 = _mm_add_ps(v96, v86);
    const __m128 v101 = _mm_shuffle_ps(v79, v98, 0x44);
    const __m128 v102 = _mm_shuffle_ps(v79, v98, 0xee);
    const __m128 v103 = _mm_shuffle_ps(v88, v100, 0x44);
    const __m128 v104 = _mm_shuffle_ps(v88, v100, 0xee);
    const __m128 v105 = _mm_shuffle_ps(v55, v55, 0x44);
    const __m128 v106 = _mm_add_ps(v99, v105);
    const __m128 v107 = _mm_shuffle_ps(v101, v101, 0x44);
    const __m128 v108 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v109 = _mm_xor_ps(v106, v108);
    const __m128 v110 = _mm_add_ps(v109, v107);
    const __m128 v111 = _mm_shuffle_ps(v55, v72, 0x44);
    const __m128 v112 = _mm_sub_ps(v90, v111);
    const __m128 v113 = _mm_shuffle_ps(v102, v102, 0x44);
    const __m128 v114 = _mm_shuffle_ps(v112, v112, 0x39);
    const __m128 v115 = _mm_add_ps(v114, v113);
    const __m128 v116 = _mm_shuffle_ps(v110, v101, 0xe4);
    const __m128 v117 = _mm_shuffle_ps(v110, v55, 0xee);
    const __m128 v118 = _mm_shuffle_ps(v115, v102, 0xe4);
    const __m128 v119 = _mm_shuffle_ps(v115, v72, 0xee);
    const __m128 v120 = _mm_shuffle_ps(v117, v119, 0xbb);
    const __m128 v121 = k4(0xbec3ef16u, 0x3ec3ef16u, 0x3ec3ef16u, 0xbec3ef16u);
    const __m128 v122 = _mm_mul_ps(v120, v121);
    const __m128 v123 = _mm_shuffle_ps(v117, v119, 0xee);
    const __m128 v124 = k4(0x3f6c835eu, 0x3f6c835eu, 0x3f6c835eu, 0x3f6c835eu);
    const __m128 v125 = _mm_mul_ps(v123, v124);
    const __m128 v126 = _mm_add_ps(v125, v122);
    const __m128 v127 = _mm_shuffle_ps(v126, v126, 0xee);
    const __m128 v128 = _mm_shuffle_ps(v126, v126, 0x44);
    const __m128 v129 = _mm_add_ps(v128, v127);
    const __m128 v130 = _mm_shuffle_ps(v126, v126, 0x93);
    const __m128 v131 = _mm_shuffle_ps(v126, v126, 0x39);
    const __m128 v132 = _mm_shuffle_ps(v116, v116, 0xee);
    const __m128 v133 = _mm_sub_ps(v130, v131);
    const __m128 v134 = _mm_shuffle_ps(v54, v73, 0x44);
    const __m128 v135 = k4(0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u);
    const __m128 v136 = _mm_mul_ps(v134, v135);
    const __m128 v137 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v138 = _mm_xor_ps(v129, v137);
    const __m128 v139 = _mm_add_ps(v138, v132);
    const __m128 v140 = _mm_shuffle_ps(v118, v118, 0xee);
    const __m128 v141 = _mm_add_ps(v133, v140);
    const __m128 v142 = _mm_shuffle_ps(v54, v73, 0x11);
    const __m128 v143 = k4(0xbf3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0xbf3504f3u);
    const __m128 v144 = _mm_mul_ps(v142, v143);
    const __m128 v145 = _mm_add_ps(v136, v144);
    const __m128 v146 = _mm_shuffle_ps(v145, v145, 0x44);
    const __m128 v147 = _mm_shuffle_ps(v145, v145, 0xee);
    const __m128 v148 = _mm_add_ps(v147, v146);
    const __m128 v149 = _mm_shuffle_ps(v145, v145, 0x93);
    const __m128 v150 = _mm_shuffle_ps(v145, v145, 0x39);
    const __m128 v151 = _mm_shuffle_ps(v103, v103, 0x44);
    const __m128 v152 = _mm_sub_ps(v149, v150);
    const __m128 v153 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v154 = _mm_xor_ps(v148, v153);
    const __m128 v155 = _mm_add_ps(v154, v151);
    const __m128 v156 = _mm_shuffle_ps(v104, v104, 0x44);
    const __m128 v157 = _mm_add_ps(v152, v156);
    const __m128 v158 = _mm_shuffle_ps(v155, v54, 0xee);
    const __m128 v159 = _mm_shuffle_ps(v155, v103, 0xe4);
    const __m128 v160 = _mm_shuffle_ps(v157, v73, 0xee);
    const __m128 v161 = _mm_shuffle_ps(v158, v160, 0xbb);
    const __m128 v162 = k4(0xbf6c835eu, 0x3f6c835eu, 0x3f6c835eu, 0xbf6c835eu);
    const __m128 v163 = _mm_mul_ps(v161, v162);
    const __m128 v164 = _mm_shuffle_ps(v158, v160, 0xee);
    const __m128 v165 = k4(0x3ec3ef15u, 0x3ec3ef15u, 0x3ec3ef15u, 0x3ec3ef15u);
    const __m128 v166 = _mm_mul_ps(v164, v165);
    const __m128 v167 = _mm_shuffle_ps(v157, v104, 0xe4);
    const __m128 v168 = _mm_add_ps(v166, v163);
    const __m128 v169 = _mm_shuffle_ps(v168, v168, 0x44);
    const __m128 v170 = _mm_shuffle_ps(v168, v168, 0xee);
    const __m128 v171 = _mm_add_ps(v170, v169);
    const __m128 v172 = _mm_shuffle_ps(v168, v168, 0x93);
    const __m128 v173 = _mm_shuffle_ps(v168, v168, 0x39);
    const __m128 v174 = _mm_shuffle_ps(v159, v159, 0xee);
    const __m128 v175 = _mm_sub_ps(v172, v173);
    const __m128 v176 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v177 = _mm_xor_ps(v171, v176);
    const __m128 v178 = _mm_add_ps(v177, v174);
    const __m128 v179 = _mm_shuffle_ps(v167, v167, 0xee);
    const __m128 v180 = _mm_add_ps(v175, v179);
    const __m128 v181 = _mm_shuffle_ps(v116, v139, 0x44);
    const __m128 v182 = _mm_shuffle_ps(v118, v141, 0x44);
    const __m128 v183 = _mm_shuffle_ps(v117, v139, 0xe4);
    const __m128 v184 = _mm_shuffle_ps(v119, v141, 0xe4);
    const __m128 v185 = _mm_shuffle_ps(v158, v178, 0xe4);
    const __m128 v186 = _mm_shuffle_ps(v160, v180, 0xe4);
    const __m128 v187 = _mm_shuffle_ps(v159, v178, 0x44);
    const __m128 v188 = _mm_shuffle_ps(v167, v180, 0x44);
    st(reinterpret_cast<char*>(end_de(a0)), v181);
    st(reinterpret_cast<char*>(end_de(a0) + 32), v182);
    st(reinterpret_cast<char*>(end_de(a0) + 64), v183);
    st(reinterpret_cast<char*>(end_de(a0) + 96), v184);
    st(reinterpret_cast<char*>(end_de(a0) + 80), v185);
    st(reinterpret_cast<char*>(end_de(a0) + 112), v186);
    st(reinterpret_cast<char*>(end_de(a0) + 16), v187);
    st(reinterpret_cast<char*>(end_de(a0) + 48), v188);
}

// 0x140d4ac90: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_d4ac90(char* a0) {
    const __m128 v1 = ld(reinterpret_cast<char*>(end_de(a0)));
    const __m128 v2 = ld(reinterpret_cast<char*>(end_de(a0) + 32));
    const __m128 v3 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v4 = ld(reinterpret_cast<char*>(end_de(a0) + 48));
    const __m128 v5 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v6 = _mm_shuffle_ps(v1, v1, 0xee);
    const __m128 v7 = ld(reinterpret_cast<char*>(end_de(a0) + 16));
    const __m128 v8 = _mm_shuffle_ps(v1, v1, 0x44);
    const __m128 v9 = ld(reinterpret_cast<char*>(end_de(a0) + 80));
    const __m128 v10 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v11 = _mm_shuffle_ps(v7, v7, 0xee);
    const __m128 v12 = _mm_shuffle_ps(v4, v4, 0xee);
    const __m128 v13 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v14 = _mm_shuffle_ps(v2, v2, 0xee);
    const __m128 v15 = _mm_xor_ps(v6, v13);
    const __m128 v16 = _mm_add_ps(v15, v8);
    const __m128 v17 = _mm_shuffle_ps(v2, v2, 0x44);
    const __m128 v18 = _mm_shuffle_ps(v4, v4, 0x44);
    const __m128 v19 = _mm_shuffle_ps(v7, v7, 0x44);
    const __m128 v20 = _mm_xor_ps(v14, v13);
    const __m128 v21 = _mm_add_ps(v11, v19);
    const __m128 v22 = _mm_xor_ps(v12, v13);
    const __m128 v23 = _mm_add_ps(v20, v17);
    const __m128 v24 = _mm_shuffle_ps(v3, v3, 0xee);
    const __m128 v25 = _mm_add_ps(v22, v18);
    const __m128 v26 = _mm_shuffle_ps(v3, v3, 0x44);
    const __m128 v27 = _mm_xor_ps(v24, v13);
    const __m128 v28 = _mm_add_ps(v27, v26);
    const __m128 v29 = _mm_shuffle_ps(v16, v16, 0x44);
    const __m128 v30 = _mm_shuffle_ps(v9, v9, 0xee);
    const __m128 v31 = _mm_xor_ps(v21, v13);
    const __m128 v32 = _mm_add_ps(v31, v29);
    const __m128 v33 = _mm_shuffle_ps(v16, v16, 0xee);
    const __m128 v34 = _mm_shuffle_ps(v7, v7, 0x4e);
    const __m128 v35 = _mm_sub_ps(v7, v34);
    const __m128 v36 = _mm_shuffle_ps(v5, v5, 0xee);
    const __m128 v37 = _mm_shuffle_ps(v5, v5, 0x44);
    const __m128 v38 = _mm_shuffle_ps(v9, v9, 0x44);
    const __m128 v39 = _mm_add_ps(v30, v38);
    const __m128 v40 = _mm_xor_ps(v36, v13);
    const __m128 v41 = _mm_add_ps(v40, v37);
    const __m128 v42 = _mm_shuffle_ps(v28, v28, 0x44);
    const __m128 v43 = _mm_shuffle_ps(v35, v35, 0x39);
    const __m128 v44 = _mm_add_ps(v43, v33);
    const __m128 v45 = _mm_shuffle_ps(v28, v28, 0xee);
    const __m128 v46 = _mm_xor_ps(v39, v13);
    const __m128 v47 = _mm_add_ps(v46, v42);
    const __m128 v48 = _mm_shuffle_ps(v9, v9, 0x4e);
    const __m128 v49 = _mm_sub_ps(v9, v48);
    const __m128 v50 = _mm_shuffle_ps(v32, v44, 0x44);
    const __m128 v51 = _mm_shuffle_ps(v32, v44, 0xee);
    const __m128 v52 = _mm_shuffle_ps(v49, v49, 0x39);
    const __m128 v53 = _mm_add_ps(v52, v45);
    const __m128 v54 = _mm_shuffle_ps(v47, v53, 0xee);
    const __m128 v55 = _mm_shuffle_ps(v47, v53, 0x44);
    const __m128 v56 = _mm_shuffle_ps(v10, v10, 0xee);
    const __m128 v57 = _mm_shuffle_ps(v10, v10, 0x44);
    const __m128 v58 = _mm_add_ps(v56, v57);
    const __m128 v59 = _mm_shuffle_ps(v23, v25, 0xee);
    const __m128 v60 = k4(0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u);
    const __m128 v61 = _mm_mul_ps(v59, v60);
    const __m128 v62 = _mm_shuffle_ps(v41, v41, 0x44);
    const __m128 v63 = _mm_shuffle_ps(v23, v25, 0x44);
    const __m128 v64 = _mm_xor_ps(v58, v13);
    const __m128 v65 = _mm_shuffle_ps(v25, v25, 0x44);
    const __m128 v66 = _mm_add_ps(v64, v62);
    const __m128 v67 = _mm_shuffle_ps(v41, v41, 0xee);
    const __m128 v68 = _mm_shuffle_ps(v10, v10, 0x4e);
    const __m128 v69 = _mm_sub_ps(v10, v68);
    const __m128 v70 = _mm_shuffle_ps(v23, v23, 0x44);
    const __m128 v71 = _mm_add_ps(v65, v70);
    const __m128 v72 = _mm_shuffle_ps(v50, v50, 0x44);
    const __m128 v73 = _mm_shuffle_ps(v50, v50, 0xee);
    const __m128 v74 = _mm_shuffle_ps(v69, v69, 0x39);
    const __m128 v75 = _mm_xor_ps(v71, v13);
    const __m128 v76 = _mm_add_ps(v74, v67);
    const __m128 v77 = _mm_add_ps(v75, v72);
    const __m128 v78 = _mm_shuffle_ps(v25, v23, 0x44);
    const __m128 v79 = _mm_sub_ps(v63, v78);
    const __m128 v80 = _mm_shuffle_ps(v23, v25, 0xbb);
    const __m128 v81 = k4(0x3f3504f3u, 0xbf3504f3u, 0xbf3504f3u, 0x3f3504f3u);
    const __m128 v82 = _mm_mul_ps(v80, v81);
    const __m128 v83 = _mm_shuffle_ps(v51, v51, 0x44);
    const __m128 v84 = _mm_shuffle_ps(v66, v76, 0xee);
    const __m128 v85 = _mm_add_ps(v61, v82);
    const __m128 v86 = _mm_shuffle_ps(v66, v76, 0x44);
    const __m128 v87 = _mm_shuffle_ps(v79, v79, 0x39);
    const __m128 v88 = _mm_add_ps(v87, v83);
    const __m128 v89 = _mm_shuffle_ps(v86, v86, 0x44);
    const __m128 v90 = _mm_shuffle_ps(v51, v51, 0xee);
    const __m128 v91 = _mm_shuffle_ps(v85, v85, 0x44);
    const __m128 v92 = _mm_shuffle_ps(v85, v85, 0xee);
    const __m128 v93 = _mm_add_ps(v92, v91);
    const __m128 v94 = _mm_shuffle_ps(v85, v85, 0x93);
    const __m128 v95 = _mm_shuffle_ps(v85, v85, 0x39);
    const __m128 v96 = _mm_sub_ps(v95, v94);
    const __m128 v97 = _mm_shuffle_ps(v55, v55, 0x44);
    const __m128 v98 = _mm_add_ps(v89, v97);
    const __m128 v99 = _mm_xor_ps(v93, v13);
    const __m128 v100 = _mm_add_ps(v99, v73);
    const __m128 v101 = _mm_add_ps(v96, v90);
    const __m128 v102 = _mm_xor_ps(v98, v13);
    const __m128 v103 = _mm_shuffle_ps(v55, v86, 0x44);
    const __m128 v104 = _mm_shuffle_ps(v77, v100, 0x44);
    const __m128 v105 = _mm_shuffle_ps(v77, v100, 0xee);
    const __m128 v106 = _mm_shuffle_ps(v104, v104, 0x44);
    const __m128 v107 = _mm_add_ps(v102, v106);
    const __m128 v108 = _mm_shuffle_ps(v88, v101, 0xee);
    const __m128 v109 = _mm_shuffle_ps(v88, v101, 0x44);
    const __m128 v110 = _mm_shuffle_ps(v86, v55, 0x44);
    const __m128 v111 = _mm_sub_ps(v103, v110);
    const __m128 v112 = _mm_shuffle_ps(v105, v105, 0x44);
    const __m128 v113 = _mm_shuffle_ps(v111, v111, 0x39);
    const __m128 v114 = _mm_add_ps(v113, v112);
    const __m128 v115 = _mm_shuffle_ps(v107, v55, 0xee);
    const __m128 v116 = _mm_shuffle_ps(v107, v104, 0xe4);
    const __m128 v117 = _mm_shuffle_ps(v114, v86, 0xee);
    const __m128 v118 = _mm_shuffle_ps(v115, v117, 0xbb);
    const __m128 v119 = k4(0x3ec3ef16u, 0xbec3ef16u, 0xbec3ef16u, 0x3ec3ef16u);
    const __m128 v120 = _mm_mul_ps(v118, v119);
    const __m128 v121 = _mm_shuffle_ps(v115, v117, 0xee);
    const __m128 v122 = k4(0x3f6c835eu, 0x3f6c835eu, 0x3f6c835eu, 0x3f6c835eu);
    const __m128 v123 = _mm_mul_ps(v121, v122);
    const __m128 v124 = _mm_shuffle_ps(v114, v105, 0xe4);
    const __m128 v125 = _mm_add_ps(v123, v120);
    const __m128 v126 = _mm_shuffle_ps(v54, v84, 0x44);
    const __m128 v127 = k4(0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u, 0x3f3504f3u);
    const __m128 v128 = _mm_mul_ps(v126, v127);
    const __m128 v129 = _mm_shuffle_ps(v125, v125, 0xee);
    const __m128 v130 = _mm_shuffle_ps(v125, v125, 0x44);
    const __m128 v131 = _mm_add_ps(v130, v129);
    const __m128 v132 = _mm_shuffle_ps(v116, v116, 0xee);
    const __m128 v133 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v134 = _mm_xor_ps(v131, v133);
    const __m128 v135 = _mm_add_ps(v134, v132);
    const __m128 v136 = _mm_shuffle_ps(v125, v125, 0x93);
    const __m128 v137 = _mm_shuffle_ps(v125, v125, 0x39);
    const __m128 v138 = _mm_sub_ps(v137, v136);
    const __m128 v139 = _mm_shuffle_ps(v124, v124, 0xee);
    const __m128 v140 = _mm_add_ps(v138, v139);
    const __m128 v141 = _mm_shuffle_ps(v54, v84, 0x11);
    const __m128 v142 = k4(0x3f3504f3u, 0xbf3504f3u, 0xbf3504f3u, 0x3f3504f3u);
    const __m128 v143 = _mm_mul_ps(v141, v142);
    const __m128 v144 = _mm_add_ps(v128, v143);
    const __m128 v145 = _mm_shuffle_ps(v144, v144, 0x44);
    const __m128 v146 = _mm_shuffle_ps(v144, v144, 0xee);
    const __m128 v147 = _mm_add_ps(v146, v145);
    const __m128 v148 = _mm_shuffle_ps(v109, v109, 0x44);
    const __m128 v149 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v150 = _mm_xor_ps(v147, v149);
    const __m128 v151 = _mm_add_ps(v150, v148);
    const __m128 v152 = _mm_shuffle_ps(v144, v144, 0x93);
    const __m128 v153 = _mm_shuffle_ps(v144, v144, 0x39);
    const __m128 v154 = _mm_sub_ps(v153, v152);
    const __m128 v155 = _mm_shuffle_ps(v108, v108, 0x44);
    const __m128 v156 = _mm_shuffle_ps(v151, v54, 0xee);
    const __m128 v157 = _mm_shuffle_ps(v151, v109, 0xe4);
    const __m128 v158 = _mm_add_ps(v154, v155);
    const __m128 v159 = _mm_shuffle_ps(v158, v84, 0xee);
    const __m128 v160 = _mm_shuffle_ps(v156, v159, 0xbb);
    const __m128 v161 = k4(0x3f6c835eu, 0xbf6c835eu, 0xbf6c835eu, 0x3f6c835eu);
    const __m128 v162 = _mm_mul_ps(v160, v161);
    const __m128 v163 = _mm_shuffle_ps(v158, v108, 0xe4);
    const __m128 v164 = _mm_shuffle_ps(v156, v159, 0xee);
    const __m128 v165 = k4(0x3ec3ef15u, 0x3ec3ef15u, 0x3ec3ef15u, 0x3ec3ef15u);
    const __m128 v166 = _mm_mul_ps(v164, v165);
    const __m128 v167 = _mm_add_ps(v166, v162);
    const __m128 v168 = _mm_shuffle_ps(v167, v167, 0x44);
    const __m128 v169 = _mm_shuffle_ps(v167, v167, 0xee);
    const __m128 v170 = _mm_add_ps(v169, v168);
    const __m128 v171 = _mm_shuffle_ps(v157, v157, 0xee);
    const __m128 v172 = k4(0x0u, 0x0u, 0x80000000u, 0x80000000u);
    const __m128 v173 = _mm_xor_ps(v170, v172);
    const __m128 v174 = _mm_add_ps(v173, v171);
    const __m128 v175 = _mm_shuffle_ps(v167, v167, 0x93);
    const __m128 v176 = _mm_shuffle_ps(v167, v167, 0x39);
    const __m128 v177 = _mm_sub_ps(v176, v175);
    const __m128 v178 = _mm_shuffle_ps(v116, v135, 0x44);
    const __m128 v179 = _mm_shuffle_ps(v124, v140, 0x44);
    const __m128 v180 = _mm_shuffle_ps(v115, v135, 0xe4);
    const __m128 v181 = _mm_shuffle_ps(v117, v140, 0xe4);
    const __m128 v182 = _mm_shuffle_ps(v163, v163, 0xee);
    const __m128 v183 = _mm_add_ps(v177, v182);
    const __m128 v184 = _mm_shuffle_ps(v157, v174, 0x44);
    const __m128 v185 = _mm_shuffle_ps(v156, v174, 0xe4);
    st(reinterpret_cast<char*>(end_de(a0)), v178);
    st(reinterpret_cast<char*>(end_de(a0) + 32), v179);
    const __m128 v186 = _mm_shuffle_ps(v159, v183, 0xe4);
    const __m128 v187 = _mm_shuffle_ps(v163, v183, 0x44);
    st(reinterpret_cast<char*>(end_de(a0) + 112), v186);
    st(reinterpret_cast<char*>(end_de(a0) + 64), v180);
    st(reinterpret_cast<char*>(end_de(a0) + 96), v181);
    st(reinterpret_cast<char*>(end_de(a0) + 16), v184);
    st(reinterpret_cast<char*>(end_de(a0) + 80), v185);
    st(reinterpret_cast<char*>(end_de(a0) + 48), v187);
}

// 0x140d51530: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_d51530(char* a0) {
    const __m128 v1 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 16)));
    const __m128 v2 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 24)));
    const __m128 v3 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 28)));
    const __m128 v4 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0))));
    const __m128 v5 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 48)));
    const __m128 v6 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 52)));
    const __m128 v7 = _mm_set_ss(_mm_cvtss_f32(v1));
    const __m128 v8 = _mm_add_ss(v2, v7);
    const __m128 v9 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 20)));
    const __m128 v10 = _mm_sub_ss(v7, v2);
    const __m128 v11 = _mm_add_ss(v3, v9);
    const __m128 v12 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 32)));
    const __m128 v13 = _mm_sub_ss(v9, v3);
    const __m128 v14 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 4)));
    const __m128 v15 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 8)));
    const __m128 v16 = _mm_sub_ss(v4, v15);
    const __m128 v17 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 36)));
    const __m128 v18 = _mm_set_ss(_mm_cvtss_f32(v14));
    const __m128 v19 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 12)));
    const __m128 v20 = _mm_add_ss(v18, v19);
    const __m128 v21 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 12)));
    const __m128 v22 = _mm_sub_ss(v14, v21);
    const __m128 v23 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 56)));
    const __m128 v24 = _mm_add_ss(v5, v23);
    const __m128 v25 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 56)));
    const __m128 v26 = _mm_sub_ss(v5, v25);
    const __m128 v27 = _mm_set_ss(_mm_cvtss_f32(v4));
    const __m128 v28 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 8)));
    const __m128 v29 = _mm_add_ss(v27, v28);
    const __m128 v30 = _mm_set_ss(_mm_cvtss_f32(v16));
    const __m128 v31 = _mm_add_ss(v13, v30);
    const __m128 v32 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 44)));
    const __m128 v33 = _mm_sub_ss(v17, v32);
    const __m128 v34 = _mm_set_ss(_mm_cvtss_f32(v17));
    const __m128 v35 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 44)));
    const __m128 v36 = _mm_add_ss(v34, v35);
    const __m128 v37 = _mm_set_ss(_mm_cvtss_f32(v12));
    const __m128 v38 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 40)));
    const __m128 v39 = _mm_add_ss(v37, v38);
    const __m128 v40 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 40)));
    const __m128 v41 = _mm_sub_ss(v12, v40);
    const __m128 v42 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 60)));
    const __m128 v43 = _mm_add_ss(v6, v42);
    const __m128 v44 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 60)));
    const __m128 v45 = _mm_sub_ss(v6, v44);
    const __m128 v46 = _mm_sub_ss(v29, v8);
    const __m128 v47 = _mm_add_ss(v29, v8);
    const __m128 v48 = _mm_set_ss(_mm_cvtss_f32(v10));
    const __m128 v49 = _mm_sub_ss(v22, v48);
    const __m128 v50 = _mm_add_ss(v48, v22);
    const __m128 v51 = _mm_add_ss(v20, v11);
    const __m128 v52 = _mm_sub_ss(v20, v11);
    const __m128 v53 = _mm_set_ss(_mm_cvtss_f32(v16));
    const __m128 v54 = _mm_sub_ss(v53, v13);
    const __m128 v55 = _mm_set_ss(_mm_cvtss_f32(v39));
    const __m128 v56 = _mm_add_ss(v24, v55);
    const __m128 v57 = _mm_set_ss(_mm_cvtss_f32(v33));
    const __m128 v58 = _mm_sub_ss(v55, v24);
    const __m128 v59 = _mm_set_ss(_mm_cvtss_f32(v46));
    const __m128 v60 = _mm_add_ss(v43, v36);
    const __m128 v61 = _mm_set_ss(_mm_cvtss_f32(v52));
    const __m128 v62 = _mm_sub_ss(v36, v43);
    const __m128 v63 = _mm_set_ss(_mm_cvtss_f32(v54));
    const __m128 v64 = _mm_sub_ss(v41, v57);
    const __m128 v65 = _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(0x3f3504f3u)));
    const __m128 v66 = _mm_add_ss(v57, v41);
    const __m128 v67 = _mm_set_ss(_mm_cvtss_f32(v58));
    const __m128 v68 = _mm_set_ss(_mm_cvtss_f32(v51));
    const __m128 v69 = _mm_add_ss(v60, v68);
    const __m128 v70 = _mm_sub_ss(v64, v26);
    const __m128 v71 = _mm_add_ss(v64, v26);
    const __m128 v72 = _mm_add_ss(v66, v26);
    const __m128 v73 = _mm_sub_ss(v66, v26);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 4), v69);
    const __m128 v74 = _mm_set_ss(_mm_cvtss_f32(v47));
    const __m128 v75 = _mm_sub_ss(v70, v45);
    const __m128 v76 = _mm_add_ss(v71, v45);
    const __m128 v77 = _mm_sub_ss(v72, v45);
    const __m128 v78 = _mm_add_ss(v73, v45);
    const __m128 v79 = _mm_set_ss(_mm_cvtss_f32(v62));
    const __m128 v80 = _mm_mul_ss(v75, v65);
    const __m128 v81 = _mm_mul_ss(v77, v65);
    const __m128 v82 = _mm_mul_ss(v78, v65);
    const __m128 v83 = _mm_mul_ss(v76, v65);
    const __m128 v84 = _mm_add_ss(v56, v74);
    const __m128 v85 = _mm_set_ss(_mm_cvtss_f32(v50));
    const __m128 v86 = _mm_add_ss(v82, v85);
    const __m128 v87 = _mm_sub_ss(v74, v56);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0)), v84);
    const __m128 v88 = _mm_add_ss(v83, v63);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 12), v86);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 32), v87);
    const __m128 v89 = _mm_add_ss(v67, v61);
    const __m128 v90 = _mm_sub_ss(v61, v67);
    const __m128 v91 = _mm_sub_ss(v63, v83);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 8), v88);
    const __m128 v92 = _mm_sub_ss(v59, v79);
    const __m128 v93 = _mm_add_ss(v79, v59);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 20), v89);
    const __m128 v94 = _mm_add_ss(v80, v49);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 40), v91);
    const __m128 v95 = _mm_sub_ss(v49, v80);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 16), v92);
    const __m128 v96 = _mm_sub_ss(v31, v81);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 48), v93);
    const __m128 v97 = _mm_add_ss(v81, v31);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 52), v90);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 24), v96);
    const __m128 v98 = _mm_set_ss(_mm_cvtss_f32(v51));
    const __m128 v99 = _mm_sub_ss(v98, v60);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 56), v97);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 28), v94);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 60), v95);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 36), v99);
    const __m128 v100 = _mm_set_ss(_mm_cvtss_f32(v50));
    const __m128 v101 = _mm_sub_ss(v100, v82);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 44), v101);
}

// 0x140d52210: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_d52210(char* a0) {
    const __m128 v1 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 24)));
    const __m128 v2 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 28)));
    const __m128 v3 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0))));
    const __m128 v4 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 48)));
    const __m128 v5 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 52)));
    const __m128 v6 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 20)));
    const __m128 v7 = _mm_set_ss(_mm_cvtss_f32(v6));
    const __m128 v8 = _mm_add_ss(v2, v7);
    const __m128 v9 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 16)));
    const __m128 v10 = _mm_sub_ss(v7, v2);
    const __m128 v11 = _mm_add_ss(v1, v9);
    const __m128 v12 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 36)));
    const __m128 v13 = _mm_sub_ss(v9, v1);
    const __m128 v14 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 4)));
    const __m128 v15 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 32)));
    const __m128 v16 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 12)));
    const __m128 v17 = _mm_sub_ss(v14, v16);
    const __m128 v18 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 56)));
    const __m128 v19 = _mm_add_ss(v4, v18);
    const __m128 v20 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 56)));
    const __m128 v21 = _mm_sub_ss(v4, v20);
    const __m128 v22 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 44)));
    const __m128 v23 = _mm_sub_ss(v12, v22);
    const __m128 v24 = _mm_set_ss(_mm_cvtss_f32(v12));
    const __m128 v25 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 44)));
    const __m128 v26 = _mm_add_ss(v24, v25);
    const __m128 v27 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 40)));
    const __m128 v28 = _mm_sub_ss(v15, v27);
    const __m128 v29 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 40)));
    const __m128 v30 = _mm_add_ss(v15, v29);
    const __m128 v31 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 8)));
    const __m128 v32 = _mm_sub_ss(v3, v31);
    const __m128 v33 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 60)));
    const __m128 v34 = _mm_add_ss(v5, v33);
    const __m128 v35 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 60)));
    const __m128 v36 = _mm_sub_ss(v5, v35);
    const __m128 v37 = _mm_set_ss(_mm_cvtss_f32(v3));
    const __m128 v38 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 8)));
    const __m128 v39 = _mm_add_ss(v37, v38);
    const __m128 v40 = _mm_sub_ss(v32, v10);
    const __m128 v41 = _mm_add_ss(v10, v32);
    const __m128 v42 = _mm_set_ss(_mm_cvtss_f32(v39));
    const __m128 v43 = _mm_set_ss(_mm_cvtss_f32(v14));
    const __m128 v44 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a0) + 12)));
    const __m128 v45 = _mm_add_ss(v43, v44);
    const __m128 v46 = _mm_sub_ss(v42, v11);
    const __m128 v47 = _mm_add_ss(v42, v11);
    const __m128 v48 = _mm_set_ss(_mm_cvtss_f32(v30));
    const __m128 v49 = _mm_add_ss(v19, v48);
    const __m128 v50 = _mm_sub_ss(v48, v19);
    const __m128 v51 = _mm_sub_ss(v45, v8);
    const __m128 v52 = _mm_add_ss(v45, v8);
    const __m128 v53 = _mm_set_ss(_mm_cvtss_f32(v17));
    const __m128 v54 = _mm_add_ss(v34, v26);
    const __m128 v55 = _mm_add_ss(v13, v53);
    const __m128 v56 = _mm_sub_ss(v53, v13);
    const __m128 v57 = _mm_set_ss(_mm_cvtss_f32(v23));
    const __m128 v58 = _mm_sub_ss(v26, v34);
    const __m128 v59 = _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(0x3f3504f3u)));
    const __m128 v60 = _mm_set_ss(_mm_cvtss_f32(v46));
    const __m128 v61 = _mm_set_ss(_mm_cvtss_f32(v28));
    const __m128 v62 = _mm_add_ss(v57, v61);
    const __m128 v63 = _mm_set_ss(_mm_cvtss_f32(v28));
    const __m128 v64 = _mm_sub_ss(v57, v63);
    const __m128 v65 = _mm_set_ss(_mm_cvtss_f32(v56));
    const __m128 v66 = _mm_set_ss(_mm_cvtss_f32(v51));
    const __m128 v67 = _mm_add_ss(v54, v52);
    const __m128 v68 = _mm_set_ss(_mm_cvtss_f32(v41));
    const __m128 v69 = _mm_sub_ss(v62, v21);
    const __m128 v70 = _mm_sub_ss(v64, v21);
    const __m128 v71 = _mm_add_ss(v62, v21);
    const __m128 v72 = _mm_add_ss(v64, v21);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 4), v67);
    const __m128 v73 = _mm_set_ss(_mm_cvtss_f32(v50));
    const __m128 v74 = _mm_add_ss(v69, v36);
    const __m128 v75 = _mm_sub_ss(v70, v36);
    const __m128 v76 = _mm_sub_ss(v71, v36);
    const __m128 v77 = _mm_add_ss(v72, v36);
    const __m128 v78 = _mm_set_ss(_mm_cvtss_f32(v58));
    const __m128 v79 = _mm_mul_ss(v74, v59);
    const __m128 v80 = _mm_mul_ss(v75, v59);
    const __m128 v81 = _mm_mul_ss(v77, v59);
    const __m128 v82 = _mm_mul_ss(v76, v59);
    const __m128 v83 = _mm_set_ss(_mm_cvtss_f32(v47));
    const __m128 v84 = _mm_add_ss(v49, v83);
    const __m128 v85 = _mm_add_ss(v81, v65);
    const __m128 v86 = _mm_sub_ss(v65, v81);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0)), v84);
    const __m128 v87 = _mm_add_ss(v82, v68);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 12), v85);
    const __m128 v88 = _mm_sub_ss(v68, v82);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 44), v86);
    const __m128 v89 = _mm_sub_ss(v66, v73);
    const __m128 v90 = _mm_add_ss(v73, v66);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 8), v87);
    const __m128 v91 = _mm_add_ss(v78, v60);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 40), v88);
    const __m128 v92 = _mm_sub_ss(v60, v78);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 20), v89);
    const __m128 v93 = _mm_sub_ss(v55, v79);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 52), v90);
    const __m128 v94 = _mm_add_ss(v79, v55);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 16), v91);
    const __m128 v95 = _mm_add_ss(v80, v40);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 48), v92);
    const __m128 v96 = _mm_sub_ss(v40, v80);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 60), v94);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 24), v95);
    const __m128 v97 = _mm_set_ss(_mm_cvtss_f32(v47));
    const __m128 v98 = _mm_sub_ss(v97, v49);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 56), v96);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 28), v93);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 32), v98);
    const __m128 v99 = _mm_set_ss(_mm_cvtss_f32(v52));
    const __m128 v100 = _mm_sub_ss(v99, v54);
    _mm_store_ss_u(reinterpret_cast<char*>(end_de(a0) + 36), v100);
}

// 0x140d68390: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_d68390(char* a0) {
    const __m128 v1 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v2 = ld(reinterpret_cast<char*>(end_de(a0) + 32));
    const __m128 v3 = ld(reinterpret_cast<char*>(end_de(a0)));
    const __m128 v4 = ld(reinterpret_cast<char*>(end_de(a0) + 48));
    const __m128 v5 = ld(reinterpret_cast<char*>(end_de(a0) + 16));
    const __m128 v6 = k4(0x3ec3ef15u, 0xbf6c835eu, 0x3f3504f3u, 0xbf3504f3u);
    const __m128 v7 = _mm_xor_ps(v6, v1);
    const __m128 v8 = k4(0x3f6c835eu, 0xbec3ef15u, 0x3f800000u, 0x0u);
    const __m128 v9 = _mm_xor_ps(v8, v1);
    const __m128 v10 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v11 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v12 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v13 = ld(reinterpret_cast<char*>(end_de(a0) + 80));
    const __m128 v14 = _mm_sub_ps(v11, v2);
    const __m128 v15 = _mm_sub_ps(v3, v12);
    const __m128 v16 = _mm_sub_ps(v13, v5);
    const __m128 v17 = k4(0x3f6c835eu, 0x3ec3ef15u, 0x3f3504f3u, 0x3f3504f3u);
    const __m128 v18 = _mm_sub_ps(v10, v4);
    const __m128 v19 = k4(0xbec3ef15u, 0xbf6c835eu, 0x0u, 0xbf800000u);
    const __m128 v20 = _mm_shuffle_ps(v6, v6, 0xb1);
    const __m128 v21 = _mm_shuffle_ps(v15, v15, 0xf5);
    const __m128 v22 = _mm_shuffle_ps(v15, v15, 0xa0);
    const __m128 v23 = _mm_xor_ps(v19, v1);
    const __m128 v24 = _mm_shuffle_ps(v17, v17, 0xb1);
    const __m128 v25 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v26 = _mm_xor_ps(v17, v25);
    const __m128 v27 = _mm_mul_ps(v22, v26);
    const __m128 v28 = _mm_shuffle_ps(v16, v16, 0xf5);
    const __m128 v29 = _mm_mul_ps(v21, v24);
    const __m128 v30 = _mm_shuffle_ps(v19, v19, 0xb1);
    const __m128 v31 = _mm_shuffle_ps(v16, v16, 0xa0);
    const __m128 v32 = _mm_mul_ps(v28, v30);
    const __m128 v33 = _mm_add_ps(v29, v27);
    const __m128 v34 = _mm_mul_ps(v31, v23);
    const __m128 v35 = _mm_shuffle_ps(v14, v14, 0xf5);
    const __m128 v36 = _mm_shuffle_ps(v14, v14, 0xa0);
    const __m128 v37 = _mm_mul_ps(v36, v7);
    const __m128 v38 = _mm_shuffle_ps(v18, v18, 0xf5);
    const __m128 v39 = _mm_add_ps(v32, v34);
    st(reinterpret_cast<char*>(end_de(a0)), v33);
    const __m128 v40 = _mm_shuffle_ps(v18, v18, 0xa0);
    const __m128 v41 = _mm_shuffle_ps(v8, v8, 0xb1);
    const __m128 v42 = _mm_mul_ps(v35, v20);
    st(reinterpret_cast<char*>(end_de(a0) + 16), v39);
    const __m128 v43 = _mm_mul_ps(v40, v9);
    const __m128 v44 = _mm_add_ps(v42, v37);
    const __m128 v45 = _mm_mul_ps(v38, v41);
    const __m128 v46 = _mm_add_ps(v45, v43);
    st(reinterpret_cast<char*>(end_de(a0) + 32), v44);
    st(reinterpret_cast<char*>(end_de(a0) + 48), v46);
    const __m128 v47 = _mm_add_ps(v12, v3);
    const __m128 v48 = _mm_add_ps(v13, v5);
    const __m128 v49 = _mm_add_ps(v10, v4);
    const __m128 v50 = _mm_add_ps(v11, v2);
    st(reinterpret_cast<char*>(end_de(a0) + 64), v47);
    const __m128 v51 = _mm_sub_ps(v33, v44);
    st(reinterpret_cast<char*>(end_de(a0) + 80), v48);
    const __m128 v52 = _mm_add_ps(v46, v39);
    const __m128 v53 = _mm_sub_ps(v46, v39);
    st(reinterpret_cast<char*>(end_de(a0) + 96), v50);
    st(reinterpret_cast<char*>(end_de(a0) + 112), v49);
    const __m128 v54 = k4(0x3f3504f3u, 0x3f3504f3u, 0x0u, 0x3f800000u);
    const __m128 v55 = k4(0x3f3504f3u, 0xbf3504f3u, 0x3f800000u, 0x0u);
    const __m128 v56 = _mm_shuffle_ps(v51, v51, 0xf5);
    const __m128 v57 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v58 = _mm_xor_ps(v55, v57);
    const __m128 v59 = _mm_shuffle_ps(v54, v54, 0xb1);
    const __m128 v60 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v61 = _mm_xor_ps(v54, v60);
    const __m128 v62 = _mm_mul_ps(v59, v56);
    const __m128 v63 = _mm_shuffle_ps(v53, v53, 0xf5);
    const __m128 v64 = _mm_shuffle_ps(v55, v55, 0xb1);
    const __m128 v65 = _mm_mul_ps(v64, v63);
    const __m128 v66 = _mm_shuffle_ps(v51, v51, 0xa0);
    const __m128 v67 = _mm_mul_ps(v66, v61);
    const __m128 v68 = _mm_shuffle_ps(v53, v53, 0xa0);
    const __m128 v69 = _mm_mul_ps(v68, v58);
    const __m128 v70 = _mm_add_ps(v44, v33);
    const __m128 v71 = _mm_add_ps(v62, v67);
    const __m128 v72 = _mm_add_ps(v65, v69);
    st(reinterpret_cast<char*>(end_de(a0)), v71);
    st(reinterpret_cast<char*>(end_de(a0) + 16), v72);
    st(reinterpret_cast<char*>(end_de(a0) + 32), v70);
    const __m128 v73 = _mm_add_ps(v72, v71);
    st(reinterpret_cast<char*>(end_de(a0) + 48), v52);
    const __m128 v74 = _mm_sub_ps(v72, v71);
    const __m128 v75 = k4(0xbf800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u);
    const __m128 v76 = _mm_shuffle_ps(v74, v74, 0x11);
    const __m128 v77 = k4(0x3f800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u);
    const __m128 v78 = _mm_mul_ps(v76, v77);
    const __m128 v79 = _mm_shuffle_ps(v74, v74, 0xee);
    const __m128 v80 = _mm_add_ps(v78, v79);
    st(reinterpret_cast<char*>(end_de(a0)), v80);
    const __m128 v81 = _mm_shuffle_ps(v73, v73, 0x44);
    const __m128 v82 = _mm_mul_ps(v81, v75);
    const __m128 v83 = _mm_shuffle_ps(v73, v73, 0xee);
    const __m128 v84 = _mm_add_ps(v82, v83);
    st(reinterpret_cast<char*>(end_de(a0) + 16), v84);
    const __m128 v85 = ld(reinterpret_cast<char*>(end_de(a0) + 48));
    const __m128 v86 = k4(0xbf800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u);
    const __m128 v87 = _mm_sub_ps(v85, v70);
    const __m128 v88 = _mm_add_ps(v85, v70);
    const __m128 v89 = _mm_shuffle_ps(v87, v87, 0x11);
    const __m128 v90 = k4(0x3f800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u);
    const __m128 v91 = _mm_mul_ps(v89, v90);
    const __m128 v92 = _mm_shuffle_ps(v87, v87, 0xee);
    const __m128 v93 = _mm_add_ps(v91, v92);
    st(reinterpret_cast<char*>(end_de(a0) + 32), v93);
    const __m128 v94 = _mm_shuffle_ps(v88, v88, 0x44);
    const __m128 v95 = _mm_mul_ps(v94, v86);
    const __m128 v96 = _mm_shuffle_ps(v88, v88, 0xee);
    const __m128 v97 = _mm_add_ps(v95, v96);
    st(reinterpret_cast<char*>(end_de(a0) + 48), v97);
    const __m128 v98 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v99 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v100 = ld(reinterpret_cast<char*>(end_de(a0) + 80));
    const __m128 v101 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v102 = _mm_sub_ps(v99, v100);
    const __m128 v103 = _mm_sub_ps(v98, v101);
    const __m128 v104 = k4(0x3f3504f3u, 0x3f3504f3u, 0x0u, 0x3f800000u);
    const __m128 v105 = k4(0x3f3504f3u, 0xbf3504f3u, 0x3f800000u, 0x0u);
    const __m128 v106 = _mm_add_ps(v101, v98);
    const __m128 v107 = _mm_add_ps(v99, v100);
    const __m128 v108 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v109 = _mm_xor_ps(v105, v108);
    const __m128 v110 = _mm_shuffle_ps(v104, v104, 0xb1);
    const __m128 v111 = k4(0x0u, 0x80000000u, 0x0u, 0x80000000u);
    const __m128 v112 = _mm_xor_ps(v104, v111);
    const __m128 v113 = _mm_shuffle_ps(v103, v103, 0xf5);
    const __m128 v114 = _mm_mul_ps(v113, v110);
    const __m128 v115 = _mm_shuffle_ps(v102, v102, 0xf5);
    const __m128 v116 = _mm_shuffle_ps(v105, v105, 0xb1);
    const __m128 v117 = _mm_mul_ps(v116, v115);
    const __m128 v118 = _mm_shuffle_ps(v102, v102, 0xa0);
    const __m128 v119 = _mm_mul_ps(v118, v109);
    const __m128 v120 = _mm_shuffle_ps(v103, v103, 0xa0);
    const __m128 v121 = _mm_mul_ps(v120, v112);
    const __m128 v122 = _mm_add_ps(v117, v119);
    const __m128 v123 = _mm_add_ps(v114, v121);
    st(reinterpret_cast<char*>(end_de(a0) + 64), v123);
    st(reinterpret_cast<char*>(end_de(a0) + 80), v122);
    st(reinterpret_cast<char*>(end_de(a0) + 96), v106);
    st(reinterpret_cast<char*>(end_de(a0) + 112), v107);
    const __m128 v124 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v125 = _mm_add_ps(v122, v124);
    const __m128 v126 = ld(reinterpret_cast<char*>(end_de(a0) + 64));
    const __m128 v127 = _mm_sub_ps(v122, v126);
    const __m128 v128 = k4(0xbf800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u);
    const __m128 v129 = _mm_shuffle_ps(v127, v127, 0x11);
    const __m128 v130 = k4(0x3f800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u);
    const __m128 v131 = _mm_mul_ps(v129, v130);
    const __m128 v132 = _mm_shuffle_ps(v127, v127, 0xee);
    const __m128 v133 = _mm_add_ps(v131, v132);
    st(reinterpret_cast<char*>(end_de(a0) + 64), v133);
    const __m128 v134 = _mm_shuffle_ps(v125, v125, 0x44);
    const __m128 v135 = _mm_mul_ps(v134, v128);
    const __m128 v136 = _mm_shuffle_ps(v125, v125, 0xee);
    const __m128 v137 = _mm_add_ps(v135, v136);
    st(reinterpret_cast<char*>(end_de(a0) + 80), v137);
    const __m128 v138 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v139 = k4(0xbf800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u);
    const __m128 v140 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v141 = _mm_sub_ps(v138, v140);
    const __m128 v142 = ld(reinterpret_cast<char*>(end_de(a0) + 96));
    const __m128 v143 = _mm_add_ps(v138, v142);
    const __m128 v144 = _mm_shuffle_ps(v141, v141, 0x11);
    const __m128 v145 = k4(0x3f800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u);
    const __m128 v146 = _mm_mul_ps(v144, v145);
    const __m128 v147 = _mm_shuffle_ps(v141, v141, 0xee);
    const __m128 v148 = _mm_add_ps(v146, v147);
    st(reinterpret_cast<char*>(end_de(a0) + 96), v148);
    const __m128 v149 = _mm_shuffle_ps(v143, v143, 0x44);
    const __m128 v150 = _mm_mul_ps(v149, v139);
    const __m128 v151 = _mm_shuffle_ps(v143, v143, 0xee);
    const __m128 v152 = _mm_add_ps(v150, v151);
    st(reinterpret_cast<char*>(end_de(a0) + 112), v152);
}

// 0x140e776a0: fluxo de dados reto (sem desvios), na ordem do disasm.
void nv_e776a0(char* a0, char* a1, char* a2) {
    const u64 i1 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(rd(reinterpret_cast<char*>(end_de(a2) + 184), 0))));
    const u64 i2 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(rd(reinterpret_cast<char*>(end_de(a2) + 188), 0))));
    const __m128 v3 = _mm_setzero_ps();
    const __m128 v4 = ld(reinterpret_cast<char*>(end_de(a0) + 176));
    const u64 i5 = rq(reinterpret_cast<char*>(end_de(a1) + 72), 0);
    const u64 i6 = i2 << 5;
    const u64 i7 = i1 << 5;
    const u64 i8 = i1 << 6;
    const u64 i9 = i2 << 6;
    const __m128 v10 = ld(reinterpret_cast<char*>(i5 + i6 * 1 + 16));
    const __m128 v11 = ld(reinterpret_cast<char*>(i5 + i7 * 1 + 16));
    const __m128 v12 = ld(reinterpret_cast<char*>(i5 + i7 * 1));
    const __m128 v13 = _mm_sub_ps(v10, v11);
    const __m128 v14 = ld(reinterpret_cast<char*>(i5 + i6 * 1));
    const u64 i15 = rq(reinterpret_cast<char*>(end_de(a1) + 80), 0);
    const __m128 v16 = ld(reinterpret_cast<char*>(end_de(a0) + 416));
    const __m128 v17 = _mm_add_ps(v13, v16);
    const __m128 v18 = ld(reinterpret_cast<char*>(end_de(a0) + 400));
    const __m128 v19 = _mm_mul_ps(v4, v18);
    const __m128 v20 = ld(reinterpret_cast<char*>(i8 + i15 * 1));
    const __m128 v21 = ld(reinterpret_cast<char*>(i8 + i15 * 1 + 32));
    const __m128 v22 = ld(reinterpret_cast<char*>(i9 + i15 * 1));
    const __m128 v23 = ld(reinterpret_cast<char*>(i9 + i15 * 1 + 16));
    const __m128 v24 = _mm_add_ps(v17, v19);
    const __m128 v25 = ld(reinterpret_cast<char*>(i9 + i15 * 1 + 32));
    const __m128 v26 = ld(reinterpret_cast<char*>(i8 + i15 * 1 + 16));
    const __m128 v27 = _mm_shuffle_ps(v24, v24, 0x55);
    const __m128 v28 = ld(reinterpret_cast<char*>(end_de(a0) + 128));
    const __m128 v29 = _mm_mul_ps(v27, v28);
    const __m128 v30 = _mm_shuffle_ps(v24, v24, 0x0);
    const __m128 v31 = ld(reinterpret_cast<char*>(end_de(a0) + 112));
    const __m128 v32 = _mm_mul_ps(v30, v31);
    const __m128 v33 = _mm_shuffle_ps(v24, v24, 0xaa);
    const __m128 v34 = ld(reinterpret_cast<char*>(end_de(a0) + 144));
    const __m128 v35 = _mm_mul_ps(v33, v34);
    const __m128 v36 = _mm_add_ps(v29, v32);
    const __m128 v37 = _mm_add_ps(v36, v35);
    const __m128 v38 = _mm_sub_ps(v3, v37);
    const __m128 v39 = _mm_shuffle_ps(v38, v38, 0x0);
    const __m128 v40 = _mm_shuffle_ps(v38, v38, 0x55);
    const __m128 v41 = _mm_mul_ps(v39, v20);
    const __m128 v42 = _mm_mul_ps(v40, v26);
    const __m128 v43 = _mm_shuffle_ps(v38, v38, 0xaa);
    const __m128 v44 = _mm_mul_ps(v39, v22);
    const __m128 v45 = _mm_add_ps(v42, v41);
    const __m128 v46 = _mm_mul_ps(v43, v21);
    const __m128 v47 = _mm_mul_ps(v40, v23);
    const __m128 v48 = _mm_mul_ps(v43, v25);
    const __m128 v49 = _mm_add_ps(v45, v46);
    const __m128 v50 = _mm_add_ps(v44, v47);
    const __m128 v51 = _mm_sub_ps(v11, v49);
    const __m128 v52 = _mm_add_ps(v50, v48);
    const __m128 v53 = _mm_add_ps(v4, v38);
    const __m128 v54 = _mm_add_ps(v10, v52);
    st(reinterpret_cast<char*>(end_de(a0) + 176), v53);
    const __m128 v55 = _mm_setzero_ps();
    const __m128 v56 = ld(reinterpret_cast<char*>(end_de(a0) + 272));
    const __m128 v57 = ld(reinterpret_cast<char*>(end_de(a0) + 352));
    const __m128 v58 = ld(reinterpret_cast<char*>(end_de(a0) + 336));
    const __m128 v59 = ld(reinterpret_cast<char*>(end_de(a0) + 288));
    const __m128 v60 = ld(reinterpret_cast<char*>(end_de(a0) + 304));
    const __m128 v61 = ld(reinterpret_cast<char*>(end_de(a0) + 256));
    const __m128 v62 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a2) + 128)));
    const __m128 v63 = _mm_shuffle_ps(v54, v54, 0x0);
    const __m128 v64 = _mm_shuffle_ps(v54, v54, 0x55);
    const __m128 v65 = _mm_shuffle_ps(v54, v54, 0xaa);
    const __m128 v66 = ld(reinterpret_cast<char*>(end_de(a0) + 368));
    const __m128 v67 = _mm_mul_ps(v65, v66);
    const __m128 v68 = _mm_mul_ps(v63, v58);
    const __m128 v69 = _mm_mul_ps(v64, v57);
    const __m128 v70 = _mm_shuffle_ps(v51, v51, 0x55);
    const __m128 v71 = _mm_mul_ps(v70, v59);
    const __m128 v72 = _mm_add_ps(v69, v68);
    const __m128 v73 = _mm_shuffle_ps(v51, v51, 0x0);
    const __m128 v74 = _mm_mul_ps(v73, v56);
    const __m128 v75 = _mm_add_ps(v72, v67);
    const __m128 v76 = _mm_shuffle_ps(v51, v51, 0xaa);
    const __m128 v77 = _mm_add_ps(v71, v74);
    const __m128 v78 = _mm_mul_ps(v76, v60);
    const __m128 v79 = ld(reinterpret_cast<char*>(end_de(a0) + 432));
    const __m128 v80 = _mm_mul_ps(v61, v79);
    const __m128 v81 = _mm_add_ps(v75, v14);
    const __m128 v82 = _mm_add_ps(v77, v78);
    const __m128 v83 = _mm_sub_ps(v81, v12);
    const __m128 v84 = _mm_sub_ps(v83, v82);
    const __m128 v85 = ld(reinterpret_cast<char*>(end_de(a0) + 448));
    const __m128 v86 = _mm_add_ps(v84, v85);
    const __m128 v87 = _mm_add_ps(v86, v80);
    const __m128 v88 = _mm_shuffle_ps(v87, v87, 0x55);
    const __m128 v89 = ld(reinterpret_cast<char*>(end_de(a0) + 208));
    const __m128 v90 = _mm_mul_ps(v88, v89);
    const __m128 v91 = _mm_shuffle_ps(v87, v87, 0x0);
    const __m128 v92 = ld(reinterpret_cast<char*>(end_de(a0) + 192));
    const __m128 v93 = _mm_mul_ps(v91, v92);
    const __m128 v94 = _mm_shuffle_ps(v87, v87, 0xaa);
    const __m128 v95 = ld(reinterpret_cast<char*>(end_de(a0) + 224));
    const __m128 v96 = _mm_mul_ps(v94, v95);
    const __m128 v97 = _mm_add_ps(v90, v93);
    const __m128 v98 = _mm_add_ps(v97, v96);
    const __m128 v99 = _mm_sub_ps(v55, v98);
    const __m128 v100 = _mm_add_ps(v61, v99);
    const __m128 v101 = _mm_shuffle_ps(v99, v99, 0x55);
    const __m128 v102 = _mm_shuffle_ps(v99, v99, 0x0);
    const __m128 v103 = _mm_mul_ps(v101, v59);
    const __m128 v104 = _mm_mul_ps(v102, v56);
    const __m128 v105 = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<char*>(end_de(a2) + 132)));
    const __m128 v106 = _mm_shuffle_ps(v99, v99, 0xaa);
    const __m128 v107 = _mm_mul_ps(v102, v58);
    const __m128 v108 = ld(reinterpret_cast<char*>(end_de(a0) + 368));
    const __m128 v109 = _mm_mul_ps(v106, v108);
    const __m128 v110 = _mm_add_ps(v104, v103);
    const __m128 v111 = _mm_mul_ps(v106, v60);
    const __m128 v112 = _mm_mul_ps(v101, v57);
    const __m128 v113 = _mm_shuffle_ps(v62, v62, 0x0);
    const __m128 v114 = _mm_add_ps(v110, v111);
    const __m128 v115 = _mm_mul_ps(v113, v99);
    const __m128 v116 = _mm_add_ps(v107, v112);
    st(reinterpret_cast<char*>(end_de(a0) + 256), v100);
    const u64 i117 = rq(reinterpret_cast<char*>(end_de(a1) + 72), 0);
    const __m128 v118 = _mm_sub_ps(v12, v115);
    const __m128 v119 = _mm_add_ps(v116, v109);
    st(reinterpret_cast<char*>(i7 + i117 * 1), v118);
    const u64 i120 = rq(reinterpret_cast<char*>(end_de(a1) + 72), 0);
    const __m128 v121 = _mm_shuffle_ps(v114, v114, 0x55);
    const __m128 v122 = _mm_setzero_ps();
    const __m128 v123 = _mm_shuffle_ps(v114, v114, 0x0);
    const __m128 v124 = _mm_mul_ps(v123, v20);
    const __m128 v125 = _mm_mul_ps(v121, v26);
    const __m128 v126 = _mm_shuffle_ps(v114, v114, 0xaa);
    const __m128 v127 = _mm_mul_ps(v126, v21);
    const __m128 v128 = _mm_add_ps(v125, v124);
    const __m128 v129 = _mm_setzero_ps();
    const __m128 v130 = _mm_add_ps(v128, v127);
    const __m128 v131 = _mm_sub_ps(v129, v130);
    const __m128 v132 = _mm_sub_ps(v51, v131);
    const __m128 v133 = _mm_shuffle_ps(v105, v105, 0x0);
    const __m128 v134 = _mm_mul_ps(v133, v99);
    st(reinterpret_cast<char*>(i7 + i120 * 1 + 16), v132);
    const u64 i135 = rq(reinterpret_cast<char*>(end_de(a1) + 72), 0);
    const __m128 v136 = _mm_add_ps(v134, v14);
    const __m128 v137 = _mm_shuffle_ps(v119, v119, 0x55);
    const __m128 v138 = _mm_mul_ps(v137, v23);
    st(reinterpret_cast<char*>(i6 + i135 * 1), v136);
    const u64 i139 = rq(reinterpret_cast<char*>(end_de(a1) + 72), 0);
    const __m128 v140 = _mm_shuffle_ps(v119, v119, 0x0);
    const __m128 v141 = _mm_mul_ps(v140, v22);
    const __m128 v142 = _mm_shuffle_ps(v119, v119, 0xaa);
    const __m128 v143 = _mm_mul_ps(v142, v25);
    const __m128 v144 = _mm_add_ps(v138, v141);
    const __m128 v145 = _mm_add_ps(v144, v143);
    const __m128 v146 = _mm_sub_ps(v122, v145);
    const __m128 v147 = _mm_add_ps(v146, v54);
    st(reinterpret_cast<char*>(i6 + i139 * 1 + 16), v147);
}


void run(long N, u64 seed) {
    auto wp = [](char* m, int off, const void* v) { wq(m, off, end_de(v)); };
    auto sem = [](Rng&, char*) {};

    // --- encadeados: malha de meias-arestas ---
    // obj@0, idx@0xc0, matriz em obj+0..0x2c; malhas/triângulo em regiões próprias.
    auto malha = [wp](Rng& r, char* m, int desc, int he, int verts, int nrm) {
        wp(m, desc + 0x38, m + he);
        wp(m, desc + 0x28, m + nrm);
        wp(m, desc + 0x20, m + verts);
        // 16 meias-arestas de 4 bytes: {vizinha relativa, vértice, face, -}
        for (int k = 0; k < 16; k++) {
            m[he + 4 * k] = static_cast<char>(static_cast<int>(r.g() % 16) - k);
            m[he + 4 * k + 1] = static_cast<char>(r.g() % 16);
            m[he + 4 * k + 2] = static_cast<char>(r.g() % 16);
        }
    };
    auto arma_e7 = [malha, wp](Rng& r, char* m) {
        wp(m, 0x88, m + 0x100);
        malha(r, m, 0x100, 0x140, 0x200, 0x300);
        wp(m, 0x80, m + 0x400);
        wd(m + 0xc0, 0, static_cast<u32>(r.g() % 3));
        wd(m + 0xc4, 0, static_cast<u32>(r.g() % 15));
    };
    roda_w<2048>("e7c0f0", N, seed, arma_e7,
        [](char* m) -> u64 { return reinterpret_cast<int(MS*)(void*, void*)>(ar.at(0x140e7c0f0))(m, m + 0xc0) & 0xff; },
        [](char* m) -> u64 { return nv_e7c0f0(m, m + 0xc0); });
    auto arma_e8 = [malha, wp](Rng& r, char* m) {
        wp(m, 0x88, m + 0x100);
        malha(r, m, 0x100, 0x140, 0x200, 0x300);
        wp(m, 0x80, m + 0x400);
        malha(r, m, 0x400, 0x440, 0x500, 0x600);
        wd(m + 0xc0, 0, static_cast<u32>(r.g() % 15));
        wd(m + 0xc4, 0, static_cast<u32>(r.g() % 15));
    };
    roda_w<2048>("e82b90", N, seed, arma_e8,
        [](char* m) -> u64 { return reinterpret_cast<int(MS*)(void*, void*)>(ar.at(0x140e82b90))(m, m + 0xc0) & 0xff; },
        [](char* m) -> u64 { return nv_e82b90(m, m + 0xc0); });

    // --- mixers: in@0, out@0x400, ganhos@0x900; n em 0..10, flag no 7º arg ---
    using MIX = void(MS*)(void*, void*, u32, void*, u64, u64, u32);
    static u32 n_, flag_;
    auto arma_mix = [](Rng& r, char*) {
        n_ = static_cast<u32>(r.g() % 11);
        flag_ = static_cast<u32>(r.g() & 1);
    };
    struct M { const char* nome; u64 va; void (*nv)(const char*, char*, u32, const char*, u32); };
    for (const M& k : {M{"d458b0", 0x140d458b0, nv_d458b0}, M{"d45b60", 0x140d45b60, nv_d45b60},
                       M{"d45d80", 0x140d45d80, nv_d45d80},
                       // mesmo cálculo dos dois acima, compilado de outra forma no exe
                       M{"d42990", 0x140d42990, nv_d45b60}, M{"d42d00", 0x140d42d00, nv_d45d80}})
        roda_w<4096>(k.nome, N / 4, seed, arma_mix,
            [&](char* m) -> u64 {
                reinterpret_cast<MIX>(ar.at(k.va))(m, m + 0x400, n_, m + 0x900, 0, 0, flag_);
                return 0;
            },
            [&](char* m) -> u64 {
                k.nv(m, m + 0x400, n_, m + 0x900, flag_);
                return 0;
            });

    // --- reamostragem: out@0, fonte@0x100, pos@0x300, passo@0x310 ---
    using RS = void(MS*)(void*, int, void*, void*, void*);
    static int ns_;
    auto arma_rs = [](Rng& r, char* m) {
        ns_ = static_cast<int>(r.g() % 25);
        // posição inicial < 8 amostras, passo < 2 amostras (32.32)
        wq(m, 0x300, r.g() % (8ull << 32));
        wq(m, 0x310, r.g() % (2ull << 32));
    };
    struct R { const char* nome; u64 va; void (*nv)(char*, int, const char*, char*, const char*); };
    for (const R& k : {R{"d44a10", 0x140d44a10, nv_d44a10}, R{"d45090", 0x140d45090, nv_d45090},
                       R{"d46530", 0x140d46530, nv_d46530},
                       R{"d467d0", 0x140d467d0, nv_d467d0}})
        roda_w<1024>(k.nome, N / 2, seed, arma_rs,
            [&](char* m) -> u64 {
                reinterpret_cast<RS>(ar.at(k.va))(m, ns_, m + 0x100, m + 0x300, m + 0x310);
                return 0;
            },
            [&](char* m) -> u64 {
                k.nv(m, ns_, m + 0x100, m + 0x300, m + 0x310);
                return 0;
            });

    // --- d4a470: in@0, out@0x200, tw@0x600. n/2 par (o original faz shufps com
    // operando de memória em in+4n-32: n/2 ímpar = #GP por desalinhamento) ---
    static int nd_;
    roda_w<2048>("d4a470", N / 2, seed, [](Rng& r, char*) { nd_ = 4 * (1 + static_cast<int>(r.g() % 16)) + static_cast<int>(r.g() & 1); },
        [](char* m) -> u64 {
            reinterpret_cast<void(MS*)(void*, void*, void*, int)>(ar.at(0x140d4a470))(m, m + 0x200, m + 0x600, nd_);
            return 0;
        },
        [](char* m) -> u64 {
            nv_d4a470(m, m + 0x200, m + 0x600, nd_);
            return 0;
        });

    // --- d68190: in@0, idx@0x600, tabela@0x800, out@0xc00; n múltiplo de 32 ---
    static int nf_;
    roda_w<4096>("d68190", N / 2, seed,
        [](Rng& r, char* m) {
            nf_ = 32 * (1 + static_cast<int>(r.g() % 8));
            for (int k = 0; k < 32; k++) wd(m + 0x600 + 4 * k, 0, static_cast<u32>(r.g() % 0x1f0));
        },
        [](char* m) -> u64 {
            using F = void(MS*)(void*, void*, int, void*, void*);
            reinterpret_cast<F>(ar.at(0x140d68190))(m, m + 0x600, nf_, m + 0x800, m + 0xc00);
            return 0;
        },
        [](char* m) -> u64 {
            nv_d68190(m, m + 0x600, nf_, m + 0x800, m + 0xc00);
            return 0;
        });

    // --- raio x triângulo: raio@0, tri@0x40, saídas@0x80/0x90 ---
    using RT = int(MS*)(void*, void*, void*, void*);
    // metade dos casos mansos com coordenadas pequenas -> há acertos
    roda_w<512>("eaf460", N, seed, sem,
        [](char* m) -> u64 { return reinterpret_cast<RT>(ar.at(0x140eaf460))(m, m + 0x40, m + 0x80, m + 0x90); },
        [](char* m) -> u64 { return nv_eaf460(m, m + 0x40, m + 0x80, m + 0x90); });
    roda_w<512>("eaf6f0", N, seed, sem,
        [](char* m) -> u64 { return reinterpret_cast<RT>(ar.at(0x140eaf6f0))(m, m + 0x40, m + 0x80, nullptr); },
        [](char* m) -> u64 { return nv_eaf6f0(m, m + 0x40, m + 0x80); });
    roda_w<512>("eaf980", N, seed, sem,
        [](char* m) -> u64 { return reinterpret_cast<RT>(ar.at(0x140eaf980))(m, m + 0x40, m + 0x80, nullptr); },
        [](char* m) -> u64 { return nv_eaf980(m, m + 0x40, m + 0x80); });

    // --- kernels retos in-place ---
    struct U { const char* nome; u64 va; void (*nv)(char*); };
    for (const U& k : {U{"d4a810", 0x140d4a810, nv_d4a810}, U{"d4ac90", 0x140d4ac90, nv_d4ac90},
                       U{"d51530", 0x140d51530, nv_d51530}, U{"d52210", 0x140d52210, nv_d52210},
                       U{"d68390", 0x140d68390, nv_d68390}})
        roda_w<512>(k.nome, N, seed, sem,
            [&](char* m) -> u64 {
                reinterpret_cast<V1>(ar.at(k.va))(m);
                return 0;
            },
            [&](char* m) -> u64 {
                k.nv(m);
                return 0;
            });

    // --- e776a0: a0@0, a1@0x200, a2@0x280, registros 32 B@0x400, 64 B@0x600 ---
    roda_w<2048>("e776a0", N, seed,
        [wp](Rng& r, char* m) {
            wp(m, 0x200 + 0x48, m + 0x400);
            wp(m, 0x200 + 0x50, m + 0x600);
            wd(m + 0x280 + 0xb8, 0, static_cast<u32>(r.g() % 8));
            wd(m + 0x280 + 0xbc, 0, static_cast<u32>(r.g() % 8));
        },
        [](char* m) -> u64 {
            reinterpret_cast<void(MS*)(void*, void*, void*)>(ar.at(0x140e776a0))(m, m + 0x200, m + 0x280);
            return 0;
        },
        [](char* m) -> u64 {
            nv_e776a0(m, m + 0x200, m + 0x280);
            return 0;
        });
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
    std::printf("\n=== F4BC float B2: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}
