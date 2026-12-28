// Fase 3 RND-2: ver include/d3priv/rnd_b.hpp. Compilar sem contração em FMA.
// Os `!(a >= b)` reproduzem o sentido de comiss + salto (NaN incluído).
// Acessos a structs usam memcpy: tipos misturados podem se sobrepor.

#include "d3priv/rnd_b.hpp"

#include <cmath>
#include <cstring>

#include "d3priv/mov_b.hpp"  // mat4_mul

namespace d3priv {
namespace {

constexpr float kEps = 9.999999974752427e-07f;  // 0x358637bd

// maxss/minss: devolvem o 2º operando quando não ordenado.
inline float maxss(float a, float b) noexcept { return a > b ? a : b; }
inline float minss(float a, float b) noexcept { return a < b ? a : b; }

template <class T>
inline T le(const void* p, std::size_t o) noexcept {
    T v;
    std::memcpy(&v, static_cast<const unsigned char*>(p) + o, sizeof v);
    return v;
}
template <class T>
inline void gr(void* p, std::size_t o, T v) noexcept {
    std::memcpy(static_cast<unsigned char*>(p) + o, &v, sizeof v);
}
inline float ff(const void* p, std::size_t o) noexcept { return le<float>(p, o); }
inline std::int32_t ii(const void* p, std::size_t o) noexcept { return le<std::int32_t>(p, o); }

inline std::uint32_t cor_empacotada(const std::uint8_t* c) noexcept {
    std::uint32_t v = (static_cast<std::uint32_t>(c[3]) << 8) | c[0];
    v = (v << 8) | c[1];
    return (v << 8) | c[2];
}

}  // namespace

// ---- 2D ----

std::int32_t ret2d_borda_mais_proxima(float* p, const float* mn, const float* mx) noexcept {
    const float px = p[0];
    const float mx0 = mx[0];
    const float mn0 = mn[0];
    const float hx = mx0 - px;
    const float py = p[1];
    const float lx = px - mn0;
    const float mn1 = mn[1];
    const float ly = py - mn1;
    const float mx1 = mx[1];
    const float hy = mx1 - py;
    const float a = minss(hx, lx);
    const float b = minss(hy, ly);
    if (!(a >= b)) {
        float v = mn0;
        if (lx >= hx) v = mx[0];
        p[0] = v;
        return !(hx > lx) ? 2 : 1;
    }
    if (!(ly >= hy)) {
        p[1] = mn1;
        return 3;
    }
    p[1] = mx1;
    return 4;
}

std::int32_t circulo_contra_ret2d(const float* circ, const float* mn, const float* mx, float* d2,
                                  float* perto) noexcept {
    float x = mn[0];
    const float cx = circ[0];
    if (cx >= x) x = minss(mx[0], cx);
    perto[0] = x;
    float y = mn[1];
    const float cy = circ[1];
    if (cy >= y) y = minss(mx[1], cy);
    perto[1] = y;
    const float dy = y - circ[1];
    const float dx = x - circ[0];
    const float r = circ[2];
    const float q = dy * dy + dx * dx;
    const bool fora = q > r * r;
    *d2 = q;
    if (fora) return 0;
    return ret2d_borda_mais_proxima(perto, mn, mx);
}

std::int32_t circulo_toca_ret_centrado(const float* circ, const float* meia) noexcept {
    const float hx = meia[0], hy = meia[1];
    const float cx = circ[0];
    float q = 0.0f;
    if (!(cx >= -hx)) {
        const float d = cx - (-hx);
        q = d * d;
    } else if (cx > hx) {
        const float d = cx - hx;
        q = d * d;
    }
    float cy = circ[1];
    if (!(cy >= -hy)) {
        cy -= -hy;
        q += cy * cy;
    } else if (cy > hy) {
        cy -= hy;
        q += cy * cy;
    }
    const float r = circ[2];
    return !(q > r * r) ? 1 : 0;
}

std::int32_t raio_circulo_2d_t(const float* orig, const float* dir, const float* circ,
                               float* t) noexcept {
    const float mx = orig[0] - circ[0];
    const float my = orig[1] - circ[1];
    const float r2 = circ[2] * circ[2];
    const float b = my * dir[1] + mx * dir[0];
    const float c = (my * my + mx * mx) - r2;
    if (c > 0.0f && b > 0.0f) return 0;
    const float disc = b * b - c;
    if (!(disc >= 0.0f)) return 0;
    const float v = -b - std::sqrt(disc);
    *t = v;
    if (!(v >= 0.0f)) gr<std::int32_t>(t, 0, 0);
    return 1;
}

std::int32_t slab_1d(float o, float d, float mn, float mx, float* tmin, float* tmax,
                     std::int32_t* face, std::int32_t base_face) noexcept {
    if (!(std::fabs(d) >= kEps)) {
        if (!(o >= mn)) return 0;
        return o > mx ? 0 : 1;
    }
    const float inv = 1.0f / d;
    const float t_mx = (mx - o) * inv;
    const float t_mn = (mn - o) * inv;
    const float lo = minss(t_mx, t_mn);
    const float hi = maxss(t_mx, t_mn);
    if (lo > ff(tmin, 0)) {
        gr<float>(tmin, 0, lo);
        gr<std::int32_t>(face, 0, static_cast<std::int32_t>(
                                      static_cast<std::uint32_t>(t_mn > t_mx ? 1 : 0) +
                                      static_cast<std::uint32_t>(base_face)));
    }
    float atual = ff(tmax, 0);
    if (!(hi >= atual)) {
        gr<float>(tmax, 0, hi);
        atual = hi;
    }
    return atual >= ff(tmin, 0) ? 1 : 0;
}

std::int32_t raio_ret2d(const float* o, const float* d, const float* mn, const float* mx,
                        float* t, float* out) noexcept {
    const float ox = o[0], oy = o[1], dx = d[0], dy = d[1];
    float lo[2] = {mn[0], mn[1]}, hi[2] = {mx[0], mx[1]};
    float tmax = 3.4028234663852886e+38f;  // 0x7f7fffff
    std::int32_t face = 0;
    gr<std::int32_t>(t, 0, 0);
    if (!slab_1d(ox, dx, lo[0], hi[0], t, &tmax, &face, 1)) return 0;
    if (!slab_1d(oy, dy, lo[1], hi[1], t, &tmax, &face, 3)) return 0;
    if (face == 0) {
        out[0] = ox;
        out[1] = oy;
        return ret2d_borda_mais_proxima(out, lo, hi);
    }
    const float v = ff(t, 0);
    const float x = v * dx + ox;
    const float y = v * dy + oy;
    float rx = lo[0], ry = lo[1];
    if (x >= rx) rx = minss(x, hi[0]);
    if (y >= ry) ry = minss(y, hi[1]);
    out[0] = rx;
    out[1] = ry;
    return face;
}

// ---- distância / escalares ----

float dist3(const float* a, const float* b) noexcept {
    const float dz = b[2] - a[2], dx = b[0] - a[0], dy = b[1] - a[1];
    return std::sqrt((dy * dy + dx * dx) + dz * dz);
}

float dist3_quadrada(const float* a, const float* b) noexcept {
    const float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
    return (dy * dy + dx * dx) + dz * dz;
}

float dist2d(const float* a, const float* b) noexcept {
    const float dx = b[0] - a[0], dy = b[1] - a[1];
    return std::sqrt(dy * dy + dx * dx);
}

float rampa_lerp(float t, const float* r) noexcept {
    if (!(t < 0.0f || t > 0.0f)) return 0.0f;  // zero ou NaN (ucomiss)
    float s = 0.0f;
    const float dur = r[14];
    if (dur > kEps) {
        const float u = (t - r[13]) / dur;
        if (u >= 0.0f) s = minss(u, 1.0f);
    }
    return (r[16] - r[15]) * s + r[15];
}

void raio_envolvente_acumula(float* maximo, const float* c, float r, float escala,
                             const float* ref) noexcept {
    float k = r;
    if (escala > 1.0f) k *= escala;
    const float dx = c[0] - ref[0], dy = c[1] - ref[1], dz = c[2] - ref[2];
    const float v = std::sqrt((dy * dy + dx * dx) + dz * dz) + k;
    if (v > *maximo) *maximo = v;
}

void medidor_uv(void* m, const void* faixa, float a, float b) noexcept {
    const float maximo = ff(m, 4);
    const float v = a * b + ff(m, 0);
    float x = 0.0f;
    if (v >= 0.0f) x = minss(maximo, v);
    gr<float>(m, 0, x);
    const float f0 = minss(ff(faixa, 0), maximo);
    const float f1 = minss(ff(faixa, 4), maximo);
    if (!(x >= f0)) {
        const float r = (ff(faixa, 0x10) - ff(faixa, 0xc)) * (x / f0) + ff(faixa, 0xc);
        gr<float>(m, 8, r);
        return;
    }
    if (x >= maximo - f1 && ii(m, 0xc) != 2 && ii(m, 0x10) == 0) {
        float r = ff(faixa, 0x14);
        if (f1 > kEps) {
            const float base = ff(faixa, 0x10);
            r = (((x - maximo) + f1) / f1) * (r - base) + ff(faixa, 0x10);
        }
        gr<float>(m, 8, r);
        return;
    }
    gr<float>(m, 8, ff(faixa, 0x10));
}

std::int32_t medidor_visivel(const void* m, const void* faixa) noexcept {
    const float maximo = ff(m, 4), v = ff(m, 0);
    if (!(v >= minss(maximo, ff(faixa, 0)))) return 1;
    if (!(v >= maximo - minss(ff(faixa, 4), maximo))) return 1;
    if (ii(m, 0xc) == 2) return 1;
    return ii(m, 0x10) != 0 ? 1 : 0;
}

float escala_ui(std::uint32_t v, float k) noexcept {
    const float x = static_cast<float>(static_cast<std::int64_t>(v));
    float t = x / (k + 2.0f);
    t += t;
    return maxss(x - t, 800.0f);
}

std::int32_t acumula_satura(float* s) noexcept {
    float v = s[1];
    if (!(v > kEps)) return 0;
    v += s[0];
    float r = 0.0f;
    if (v >= 0.0f) r = minss(v, 1.0f);
    s[0] = r;
    return 1;
}

float razao_com_tempo(float a, std::int32_t n) noexcept {
    const float x = maxss(a, 0.0f);
    const float d = static_cast<float>(n) * 5.0f + x;
    return d > kEps ? x / d : 0.0f;
}

std::int32_t curva_de_queda(std::int32_t modo, float d, float mn, float mx, float* out,
                            float k) noexcept {
    if (!out) return 0x1f;
    if (!(d > mn) || !(k > 0.0f)) {
        *out = 1.0f;
        return 0;
    }
    if (k < 1.0f || k > 1.0f) d = (d - mn) * k + mn;
    switch (modo) {
        case 0:
        case 1: {
            if (d >= mx) {
                *out = 0.0f;
                return 0;
            }
            const float v = (mx - d) / (mx - mn);
            *out = v;
            if (modo == 0) *out = v * v;
            return 0;
        }
        case 2:
            *out = mn / minss(d, mx);
            return 0;
        case 3: {
            if (d >= mx) {
                *out = 0.0f;
                return 0;
            }
            float a = (mx - d) / (mx - mn);
            const float b = mn / d;
            a *= a;
            *out = minss(a, b);
            return 0;
        }
        case 4: *out = 1.0f; return 0;
        default: return 0;
    }
}

void interpolacao_prepara(void* o, std::int32_t passos) noexcept {
    float a = ff(o, 0x34), c = ff(o, 0x38), e = ff(o, 0x3c);
    gr<std::int32_t>(o, 0x30, passos);
    if (passos == 0) {
        const float g = ff(o, 0x44);
        gr<float>(o, 0x10, a);
        const float f = ff(o, 0x40);
        gr<float>(o, 0x1c, f);
        gr<std::uint32_t>(o, 0x20, le<std::uint32_t>(&g, 0));
        gr<float>(o, 0x14, c);
        gr<float>(o, 0x18, e);
        gr<std::uint32_t>(o, 0x00, le<std::uint32_t>(&f, 0) ^ 0x80000000u);
        gr<std::uint32_t>(o, 0x04, le<std::uint32_t>(&g, 0) ^ 0x80000000u);
        gr<float>(o, 0x08, c);
        gr<float>(o, 0x0c, e);
        return;
    }
    a -= ff(o, 0x10);
    c -= ff(o, 0x14);
    e -= ff(o, 0x18);
    const float inv = 1.0f / static_cast<float>(passos);
    const float f = ff(o, 0x40) - ff(o, 0x1c);
    gr<float>(o, 0x48, a * inv);
    const float g = ff(o, 0x44) - ff(o, 0x20);
    gr<float>(o, 0x4c, c * inv);
    gr<float>(o, 0x50, e * inv);
    gr<float>(o, 0x58, g * inv);
    gr<float>(o, 0x54, f * inv);
}

__m128 floor_ps4(__m128 x) noexcept {
    const __m128 sinal = _mm_set1_ps(-0.0f);
    const __m128 lim = _mm_set1_ps(8388608.0f);
    const __m128 um = _mm_set1_ps(1.0f);
    const __m128 ab = _mm_andnot_ps(sinal, x);
    const __m128 grande = _mm_cmplt_ps(lim, ab);
    __m128 r = _mm_sub_ps(_mm_add_ps(ab, lim), lim);
    r = _mm_or_ps(r, _mm_and_ps(sinal, x));
    r = _mm_sub_ps(r, _mm_and_ps(_mm_cmplt_ps(x, r), um));
    return _mm_or_ps(_mm_and_ps(x, grande), _mm_andnot_ps(grande, r));
}

// ---- grade / retângulo / UI ----

void mundo_para_celula(const void* g, const float* p, void* out) noexcept {
    const float x = (ff(p, 0) - ff(g, 0x10)) / (ff(g, 0x18) - ff(g, 0x10)) *
                    static_cast<float>(ii(g, 0x34));
    gr<std::int32_t>(out, 4, _mm_cvttss_si32(_mm_set_ss(x)));
    const float h = ff(g, 0x1c) - ff(g, 0x14);
    const float y = (ff(p, 4) - ff(g, 0x14)) / h * static_cast<float>(ii(g, 0x30));
    gr<std::int32_t>(out, 0, _mm_cvttss_si32(_mm_set_ss(y)));
}

void mundo_para_celula_f(const void* g, float x, float y, float* out) noexcept {
    const float w = ff(g, 0x18) - ff(g, 0x10);
    x = (x - ff(g, 0x10)) / w * static_cast<float>(ii(g, 0x34));
    gr<float>(out, 4, x);
    const float h = ff(g, 0x1c) - ff(g, 0x14);
    y = (y - ff(g, 0x14)) / h * static_cast<float>(ii(g, 0x30));
    gr<float>(out, 0, y);
}

void ret_de_pos_tamanho(float* out, float x, float y, float w, float h,
                        const float* off) noexcept {
    y += off[1];
    x += off[0];
    out[1] = y;
    y += h;
    out[0] = x;
    x += w;
    out[3] = y;
    out[2] = x;
}

void ret_soma_offset(const float* a, const float* c, const float* b, float* out) noexcept {
    float x = a[0] + b[0];
    out[0] = x;
    float y = a[1] + b[1];
    out[1] = y;
    x += c[0];
    out[2] = x;
    y += c[1];
    out[3] = y;
}

void ui_monta_quad(void* verts, const float* ret, const void* uv1, const void* uv2,
                   const std::uint8_t* cor1, const std::uint8_t* cor2, float desloc, float z,
                   std::int32_t inverte_x, std::int32_t inverte_y) noexcept {
    const std::uint32_t c1 = cor_empacotada(cor1);
    const std::uint32_t c2 = cor_empacotada(cor2);
    const float sx = inverte_x ? -1.0f : 1.0f;
    const float sy = inverte_y ? -1.0f : 1.0f;
    const float x0 = ret[0];
    const float w = std::fabs(x0 - ret[2]) * 0.5f;
    const float h = std::fabs(ret[5] - ret[3]) * 0.5f;
    const float cy = h + ret[1];
    const float cx = x0 + w;
    struct Canto {
        float dx, dy;
        int uv;
    };
    const Canto diferentes[4] = {{w, -h, 1}, {w, h, 2}, {-w, -h, 0}, {-w, h, 3}};
    const Canto iguais[4] = {{-w, -h, 0}, {-w, h, 3}, {w, -h, 1}, {w, h, 2}};
    const Canto* cantos = inverte_x == inverte_y ? iguais : diferentes;
    for (int i = 0; i < 4; i++) {
        const Canto& k = cantos[i];
        const float y = (cy + k.dy * sy) + desloc;
        const float x = (cx + k.dx * sx) + desloc;
        unsigned char* v = static_cast<unsigned char*>(verts) + 0x2c * i;
        gr<float>(v, 0x00, x);
        gr<float>(v, 0x04, y);
        gr<float>(v, 0x08, z);
        gr<std::uint32_t>(v, 0x0c, c1);
        gr<std::uint32_t>(v, 0x10, c2);
        gr<std::uint32_t>(v, 0x14, le<std::uint32_t>(uv1, 8 * k.uv));
        gr<std::uint32_t>(v, 0x18, le<std::uint32_t>(uv1, 8 * k.uv + 4));
        gr<std::uint32_t>(v, 0x1c, le<std::uint32_t>(uv2, 8 * k.uv));
        gr<std::uint32_t>(v, 0x20, le<std::uint32_t>(uv2, 8 * k.uv + 4));
        gr<float>(v, 0x24, x);
        gr<float>(v, 0x28, y);
    }
}

// ---- vértices / matriz / câmera ----

void skin_transforma_pontos(const float* src, std::int32_t n, const void* idx, const float* pal,
                            float* dst) noexcept {
    // A original desenrola em 4; cada componente relê a origem depois das
    // escritas anteriores (vale para src == dst).
    for (std::int64_t i = 0; i < n; i++) {
        const float* s = src + 3 * i;
        float* d = dst + 3 * i;
        const float* m = pal + 16 * static_cast<std::int64_t>(ii(idx, static_cast<std::size_t>(i) * 0x18));
        d[0] = (s[1] * m[4] + s[0] * m[0]) + (s[2] * m[8] + m[12]);
        d[1] = (s[1] * m[5] + s[0] * m[1]) + (s[2] * m[9] + m[13]);
        d[2] = (s[1] * m[6] + s[0] * m[2]) + (s[2] * m[10] + m[14]);
    }
}

float* mat4_copia(float* out, const float* m) noexcept {
    std::memmove(out, m, 64);
    return out;
}

namespace {

// projeção[0] e [5] escalados.
void camera_ajusta(float* proj, const float* escala) noexcept {
    proj[0] = escala[0] * proj[0];
    proj[5] = escala[1] * proj[5];
}

// deslocamento (se não nulo) multiplicado à direita.
void camera_desloca(float* proj, const float* desloc) noexcept {
    const float x = desloc[0];
    // ucomiss: NaN conta como zero.
    if (!(x < 0.0f || x > 0.0f) && !(desloc[1] < 0.0f || desloc[1] > 0.0f)) return;
    float t[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    t[13] = desloc[1];
    t[12] = x;
    float tmp[16];
    mat4_mul(proj, tmp, t);
    mat4_copia(proj, tmp);
}

}  // namespace

void camera_monta_ortho(float* cam, float h, float aspecto, float zn, float zf,
                        const float* escala, const float* desloc) noexcept {
    float* proj = cam + 100;
    mat4_ortho(proj, h, aspecto, zn, zf, 1);
    camera_ajusta(proj, escala);
    camera_desloca(proj, desloc);
    mat4_copia(cam + 116, proj);
    const float m = h * 0.5f;
    cam[32] = m;
    const float l = m * escala[1] * aspecto / escala[0];
    cam[35] = m;
    cam[33] = l;
    cam[34] = l;
}

void camera_monta_perspectiva(float* cam, float fovy, float aspecto, float zn, float zf,
                              const float* escala, const float* desloc, TanfFn tanf_fn) noexcept {
    float* base = cam + 116;
    float* proj = cam + 100;
    mat4_perspectiva(base, fovy, aspecto, zn, zf, 1, tanf_fn);
    const std::uint32_t n = le<std::uint32_t>(cam, 0x230);
    if (n != 0) {  // grade n x n de subpixels
        const std::uint32_t i = le<std::uint32_t>(cam, 0x22c);
        const std::uint32_t col = i % n, lin = i / n;
        const float fn = static_cast<float>(n);
        const float fm = static_cast<float>(n - 1);
        float t[16] = {fn, 0, 0, 0, 0, fn, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        const float dc = static_cast<float>(col);
        t[12] = fm - (dc + dc);
        const float dl = static_cast<float>(lin);
        t[13] = fm - (dl + dl);
        float tmp[16];
        mat4_mul(base, tmp, t);
        mat4_copia(base, tmp);
    }
    mat4_copia(proj, base);
    camera_ajusta(proj, escala);
    camera_desloca(proj, desloc);
    const float tg = tanf_fn(fovy * 0.5f);
    float longe = tg * zf;
    const float perto = tg * zn;
    cam[32] = longe;
    longe = longe * escala[1] * aspecto / escala[0];
    cam[35] = perto;
    cam[33] = longe;
    cam[34] = perto * escala[1] * aspecto / escala[0];
}

// ---- serialização / RNG / hash / texto ----

float variante_para_f32(const void* v) noexcept {
    switch (ii(v, 0x20)) {
        case 1: return static_cast<float>(ii(v, 0));
        case 2: return static_cast<float>(static_cast<std::int64_t>(le<std::uint32_t>(v, 0)));
        case 3: return static_cast<float>(le<std::int64_t>(v, 0));
        case 4: {
            const std::uint64_t u = le<std::uint64_t>(v, 0);
            if (static_cast<std::int64_t>(u) >= 0)
                return static_cast<float>(static_cast<std::int64_t>(u));
            const float m = static_cast<float>(static_cast<std::int64_t>((u >> 1) | (u & 1)));
            return m + m;
        }
        default: return ff(v, 0);
    }
}

std::uint32_t rng_mwc(std::uint32_t* s) noexcept {
    const std::uint32_t carry = s[1];
    const std::uint64_t r = static_cast<std::uint64_t>(s[0]) * 0x6ac690c5ull + carry;
    s[0] = static_cast<std::uint32_t>(r);
    s[1] = static_cast<std::uint32_t>(r >> 32);
    return static_cast<std::uint32_t>(r);
}

void rng_faixa_f32(float* out, const void* faixa, std::uint32_t* s) noexcept {
    if (le<std::uint8_t>(faixa, 0x30) & 0x10) {
        const float lo = ff(faixa, 0x20);
        const float hi = ff(faixa, 0x28);
        const float r = static_cast<float>(static_cast<std::int64_t>(rng_mwc(s)));
        gr<float>(out, 0, r * 2.3283064365386963e-10f * lo * (hi - lo));
        return;
    }
    const float r = static_cast<float>(static_cast<std::int64_t>(rng_mwc(s)));
    gr<float>(out, 0, r * 1.52587890625e-05f);
}

std::uint32_t fnv1a_u32(std::uint32_t v) noexcept {
    std::uint32_t h = 0x811c9dc5u;
    for (int i = 0; i < 4; i++) h = (h ^ ((v >> (8 * i)) & 0xffu)) * 0x1000193u;
    return h;
}

std::uint32_t hash_mistura_u32(std::uint32_t* s) noexcept {
    std::uint32_t h = *s;
    h ^= h << 3;
    h += h >> 5;
    h ^= h << 4;
    h += h >> 17;
    h ^= h << 25;
    h += h >> 6;
    *s = h;
    return h;
}

std::uint8_t* varint_grava(std::uint64_t v, std::uint8_t* out) noexcept {
    int n = 1;
    while (n < 10 && (v >> (7 * n)) != 0) n++;
    for (int i = n - 1; i >= 0; i--)
        out[i] = static_cast<std::uint8_t>((v >> (7 * i)) | 0x80);
    out[n - 1] &= 0x7f;
    return out + n;
}

std::uint64_t u64_be_le(const std::uint8_t* p) noexcept {
    std::uint64_t v = 0;
    for (int i = 0; i < 8; i++) v = (v << 8) | p[i];
    return v;
}

std::int32_t utf32_para_utf16(std::uint32_t cp, std::uint16_t* out, std::uint32_t* est) noexcept {
    std::uint32_t e = *est;
    if (e & 0x3000000u) {  // segunda metade do par
        e &= 0xccffffffu;
        *est = e;
        *out = static_cast<std::uint16_t>((e & 0x3ff) | 0xdc00);
        return 0;
    }
    if (cp >= 0x110000u) return 3;
    if (cp < 0x10000u && (cp & 0xf800u) == 0xd800u) return 3;
    if ((cp & 0xfffeu) == 0xfffeu) return 3;
    if (cp - 0xfdd0u <= 0x1fu) return 3;
    if (cp < 0x10000u) {
        *out = static_cast<std::uint16_t>(cp);
        return 0;
    }
    e = ((e ^ cp) & 0xffffffu) ^ e;
    e = (e & ~(1u << 25)) | (1u << 24);
    e = (e & ~(1u << 29)) | (1u << 28);
    *est = e;
    std::uint16_t a = static_cast<std::uint16_t>((e >> 16) - 1u);
    a = static_cast<std::uint16_t>(a | 0xff60);
    a = static_cast<std::uint16_t>(a << 6);
    *out = static_cast<std::uint16_t>(a | ((e >> 10) & 0x3f));
    return 2;
}

}  // namespace d3priv
