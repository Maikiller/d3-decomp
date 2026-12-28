// Contrato e proveniencia: d3priv/col_b.hpp. Comparacoes reproduzem COMISS:
//   jae = (a >= b); jb = !(a >= b); ja = (a > b); jbe = !(a > b).
// MINSS a,b = a < b ? a : b ; MAXSS a,b = a > b ? a : b (NaN devolve b).

#include "d3priv/col_b.hpp"
#include "d3priv/col_a.hpp"  // raio_esfera_limitado, cilindro_toca_esfera
#include "d3priv/mov_a.hpp"  // quat_rotaciona_vec3 (mesmas contas de 0x1405ab8a0)

#include <cfloat>
#include <cmath>
#include <cstring>

#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {

constexpr float kEpsLen = 9.999999974752427e-07f;  // 0x140fcd918
constexpr float kGrade = 0.4000000059604645f;      // 0x140fe6818
constexpr float kRaiz3 = 1.7320507764816284f;      // 0x1413e02b0 (.data)
constexpr float kEixoCapsula[3] = {1.0f, 0.0f, 0.0f};  // 0x1413e0c40 (.data)

inline float mn_ss(float a, float b) noexcept { return a < b ? a : b; }
inline float mx_ss(float a, float b) noexcept { return a > b ? a : b; }

// copia de 32 bits sem passar por registrador FP
inline void copia(void* d, const void* s) noexcept {
    std::uint32_t u;
    std::memcpy(&u, s, 4);
    std::memcpy(d, &u, 4);
}
inline std::int32_t li(const std::int32_t* p) noexcept {
    std::int32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
inline void gi(std::int32_t* p, std::int32_t v) noexcept { std::memcpy(p, &v, 4); }

// CVTTSS2SI de 32 bits: NaN ou fora da faixa = 0x80000000
inline std::int32_t cvtt(float x) noexcept {
    if (x >= -2147483648.0f && x < 2147483648.0f) return static_cast<std::int32_t>(x);
    return INT32_MIN;
}
inline std::int32_t soma32(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
inline std::int32_t sub32(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

// 0x14018bc40: quaternion -> matriz 3x3 (eixos nas linhas)
void quat_para_mat3(const float* q, float* m) noexcept {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float zy = z * y, yx = y * x, zx = z * x, wx = w * x, wy = w * y, wz = w * z;
    float yy2 = y * y, xx2 = x * x, zz2 = z * z;
    yy2 = yy2 + yy2;
    xx2 = xx2 + xx2;
    zz2 = zz2 + zz2;
    m[3] = (yx - wz) + (yx - wz);
    m[0] = 1.0f - (yy2 + zz2);
    m[2] = (zx - wy) + (zx - wy);
    m[6] = (zx + zx) + (wy + wy);
    m[4] = 1.0f - (zz2 + xx2);
    m[1] = (yx + yx) + (wz + wz);
    m[8] = 1.0f - (yy2 + xx2);
    m[5] = (wx + wx) + (zy + zy);
    m[7] = (zy - wx) + (zy - wx);
}

}  // namespace

int slab_eixo(float e, float d, float h, float* tmin, float* tmax) noexcept {
    if (std::fabs(d) > kEpsLen) {
        const float inv = 1.0f / d;
        const float t1 = (e - h) * inv;
        const float t2 = (e + h) * inv;
        const float lo = mn_ss(t1, t2);
        const float hi = mx_ss(t1, t2);
        if (lo > *tmin) *tmin = lo;
        float mx = *tmax;
        if (!(hi >= mx)) {
            *tmax = hi;
            mx = hi;
        }
        if (!(mx >= *tmin)) return 0;
        if (!(mx >= 0.0f)) return 0;
        return 1;
    }
    if (-e - h > 0.0f) return 0;
    return h - e >= 0.0f ? 1 : 0;
}

int raio_ret2d(const float* raio, const float* ret, float* t, float tmax) noexcept {
    const float x1 = ret[2], y1 = ret[3], x0 = ret[0], y0 = ret[1];
    const float ex = (x0 + x1) * 0.5f - raio[0];
    const float hx = (x1 - x0) * 0.5f;
    const float ey = (y0 + y1) * 0.5f - raio[1];
    const float hy = (y1 - y0) * 0.5f;
    float tmin = -FLT_MAX;
    if (!slab_eixo(ex, raio[2], hx, &tmin, &tmax)) return 0;
    if (!slab_eixo(ey, raio[3], hy, &tmin, &tmax)) return 0;
    const float k = tmin > kEpsLen ? tmin : tmax;
    *t = mx_ss(k, 0.0f);
    return 1;
}

// Cada leitura vem depois das escritas anteriores em *t, como na original.
int raio_cilindro(const float* raio, const float* cil, float* t) noexcept {
    const float ex = raio[0] - cil[0];
    const float ey = raio[1] - cil[1];
    const float c = (ey * ey + ex * ex) - cil[4] * cil[4];
    if (!(c > 0.0f)) {
        const float z = raio[2], base = cil[2];
        if (z >= base && !(z > base + cil[3])) {
            std::memset(t, 0, 4);
            return 1;
        }
    }
    float melhor = 1.0f;
    int achou = 0;
    *t = 1.0f;
    const float dx = raio[3], dy = raio[4];
    const float a = dy * dy + dx * dx;
    if (a > kEpsLen) {
        const float b = dx * ex + dy * ey;
        float disc = b * b - a * c;
        if (!(disc >= 0.0f)) return 0;
        disc = std::sqrt(disc);
        if (b > disc) return 0;
        const float t1 = (-b - disc) / a;
        melhor = t1;
        *t = t1;
        bool lateral = false;
        if (t1 >= 0.0f) {
            const float z = (raio[2] - cil[2]) + t1 * raio[5];
            lateral = z >= 0.0f && !(z > cil[3]);
        }
        if (lateral) {
            achou = 1;
        } else {
            const float t2 = (disc - b) / a;
            *t = t2;
            melhor = t2;
            if (t2 >= 0.0f) {
                const float z = (raio[2] - cil[2]) + t2 * raio[5];
                if (z >= 0.0f && !(z > cil[3])) achou = 1;
            }
        }
    }
    const float dz = raio[5];
    if (!(std::fabs(dz) > kEpsLen)) return achou;
    {  // tampa de baixo
        const float k = (cil[2] - raio[2]) / dz;
        const float r2 = cil[4] * cil[4];
        const float x = (k * raio[3] + raio[0]) - cil[0];
        const float y = (k * raio[4] + raio[1]) - cil[1];
        if (!(x * x + y * y >= r2)) {
            melhor = mn_ss(melhor, k);
            achou = 1;
            *t = melhor;
        }
    }
    {  // tampa de cima
        const float topo = cil[3] + cil[2];
        const float r2 = cil[4] * cil[4];
        const float k = (topo - raio[2]) / raio[5];
        const float x = (k * raio[3] + raio[0]) - cil[0];
        const float y = (k * raio[4] + raio[1]) - cil[1];
        if (x * x + y * y >= r2) return achou;
        melhor = mn_ss(melhor, k);
        *t = melhor;
    }
    return 1;
}

int raio_cilindro_limitado(const float* raio, const float* cil, float* t) noexcept {
    if (!raio_cilindro(raio, cil, t)) return 0;
    return !(*t > raio[6]) ? 1 : 0;
}

int capsula_toca_esfera(const float* cap, const float* esf) noexcept {
    float r[7], e[4], t;
    r[0] = cap[0];
    r[1] = cap[1];
    r[2] = cap[2];
    r[3] = cap[3] - cap[0];
    r[4] = cap[4] - cap[1];
    r[5] = cap[5] - cap[2];
    e[0] = esf[0];
    e[1] = esf[1];
    e[2] = esf[2];
    e[3] = cap[6] + esf[3];
    float len = std::sqrt((r[4] * r[4] + r[3] * r[3]) + r[5] * r[5]);
    if (len > kEpsLen) {
        const float inv = 1.0f / len;
        r[3] *= inv;
        r[4] *= inv;
        r[5] *= inv;
    } else {
        len = 0.0f;  // direcao fica sem normalizar
    }
    r[6] = len;
    return raio_esfera_limitado(r, e, &t, nullptr);
}

int capsula_toca_cilindro(const float* cap, const float* cil, float* t) noexcept {
    const float rc = cap[6];
    float c[5], r[7];
    c[0] = cil[0];
    c[1] = cil[1];
    c[2] = cil[2] - rc;
    c[3] = (rc + rc) + cil[3];
    c[4] = rc + cil[4];
    r[0] = cap[0];
    r[1] = cap[1];
    r[2] = cap[2];
    r[3] = cap[3] - cap[0];
    r[4] = cap[4] - cap[1];
    r[5] = cap[5] - cap[2];
    const float len = std::sqrt((r[4] * r[4] + r[3] * r[3]) + r[5] * r[5]);
    if (len > kEpsLen) {
        const float inv = 1.0f / len;
        r[6] = len;
        r[3] *= inv;
        r[4] *= inv;
        r[5] *= inv;
        return raio_cilindro_limitado(r, c, t);
    }
    const float e[4] = {r[0], r[1], r[2], rc};
    const int hit = cilindro_toca_esfera(c, e);
    if (hit) std::memset(t, 0, 4);
    return hit;
}

// Rele quat e semi antes de cada eixo (as saidas podem sobrepor o obb).
void obb_eixos(const float* obb, float* ex, float* ey, float* ez) noexcept {
    float v[3], o[3];
    v[0] = obb[7];
    v[1] = v[2] = 0.0f;
    quat_rotaciona_vec3(obb, o, v);
    std::memcpy(ex, o, 12);
    v[0] = v[2] = 0.0f;
    v[1] = obb[8];
    quat_rotaciona_vec3(obb, o, v);
    std::memcpy(ey, o, 12);
    v[0] = v[1] = 0.0f;
    v[2] = obb[9];
    quat_rotaciona_vec3(obb, o, v);
    std::memcpy(ez, o, 12);
}

// Canto i: bit0 = +x, bit1 = +y, bit2 = +z. Rele o centro a cada canto.
void obb_cantos(const float* obb, float* v) noexcept {
    float ex[3], ey[3], ez[3];
    obb_eixos(obb, ex, ey, ez);
    for (int i = 0; i < 8; i++) {
        float p[3];
        for (int k = 0; k < 3; k++) {
            const float c = obb[4 + k];
            float s = (i & 1) ? ex[k] + c : c - ex[k];
            s = (i & 2) ? s + ey[k] : s - ey[k];
            s = (i & 4) ? s + ez[k] : s - ez[k];
            p[k] = s;
        }
        v[3 * i] = p[0];
        v[3 * i + 1] = p[1];
        v[3 * i + 2] = p[2];
    }
}

void ponto_mais_proximo_obb(const float* p, const float* obb, float* r) noexcept {
    float m[9];
    quat_para_mat3(obb, m);
    const float cx = obb[4];
    r[0] = cx;
    const float cy = obb[5];
    r[1] = cy;
    const float cz = obb[6];
    r[2] = cz;
    const float dx = p[0] - obb[4];
    const float dy = p[1] - obb[5];
    const float dz = p[2] - obb[6];

    const float h0 = obb[7];
    float k = (dy * m[1] + dx * m[0]) + dz * m[2];
    k = mx_ss(mn_ss(k, h0), -h0);
    float x = m[0] * k + cx, y = m[1] * k + cy, z = m[2] * k + cz;
    r[0] = x;
    r[1] = y;
    r[2] = z;

    const float h1 = obb[8];
    k = (dx * m[3] + dy * m[4]) + dz * m[5];
    k = mx_ss(mn_ss(k, h1), -h1);
    x = m[3] * k + x;
    y = m[4] * k + y;
    z = m[5] * k + z;
    r[0] = x;
    r[1] = y;
    r[2] = z;

    const float h2 = obb[9];
    k = (dx * m[6] + dy * m[7]) + dz * m[8];
    k = mx_ss(mn_ss(k, h2), -h2);
    r[0] = m[6] * k + x;
    r[1] = m[7] * k + y;
    r[2] = m[8] * k + z;
}

int esfera_toca_obb(const float* esf, const float* obb, float* r) noexcept {
    float q[3];
    ponto_mais_proximo_obb(esf, obb, q);
    const float x = esf[0] - q[0], y = esf[1] - q[1], z = esf[2] - q[2];
    const float r2 = esf[3] * esf[3];
    const int hit = r2 >= (y * y + x * x) + z * z ? 1 : 0;
    if (r) std::memcpy(r, q, 12);
    return hit;
}

int raio_obb_2d(const float* raio, const float* obb, float* t, float* p) noexcept {
    const float conj[4] = {-obb[0], -obb[1], -obb[2], obb[3]};
    const float menos_c[3] = {-obb[4], -obb[5], -obb[6]};
    float c[3];
    quat_rotaciona_vec3(conj, c, menos_c);
    const float cx = conj[0], cy = conj[1], cz = conj[2], w = conj[3];

    const float o0 = raio[0], o1 = raio[1];
    const float t0 = o0 * w - o1 * cz;
    const float t1 = o0 * cz + o1 * w;
    const float t3 = o1 * cy + o0 * cx;
    const float d0 = raio[2], d1 = raio[3];
    const float u0 = d0 * w - d1 * cz;
    const float u1 = d1 * w + cz * d0;
    const float u3 = cy * d1 + cx * d0;

    float r2[4], ret[4];
    r2[0] = ((cx * t3 - t1 * cz) + t0 * w) + c[0];
    r2[1] = (t0 * cz + cy * t3) + (t1 * w + c[1]);
    r2[2] = (cx * u3 - cz * u1) + w * u0;
    r2[3] = (cy * u3 + cz * u0) + w * u1;
    ret[0] = -obb[7];
    ret[1] = -obb[8];
    ret[2] = obb[7];
    ret[3] = obb[8];
    if (!raio_ret2d(r2, ret, t, raio[4])) return 0;
    if (p) {
        const float k = *t;
        const float y = k * raio[3] + raio[1];
        const float x = k * raio[2] + raio[0];
        p[1] = y;
        p[0] = x;
    }
    return 1;
}

void capsula_de_transform(float* cap, const float* tr, float raio, float meia_alt) noexcept {
    float a[3];
    quat_rotaciona_vec3(tr, a, kEixoCapsula);
    const float x = a[0] * meia_alt, y = a[1] * meia_alt, z = a[2] * meia_alt;
    const float x0 = tr[4] - x, y0 = tr[5] - y, pz = tr[6];
    cap[0] = x0;
    cap[1] = y0;
    cap[2] = pz - z;
    // rele a posicao depois de escrever p0
    const float z1 = z + tr[6], x1 = x + tr[4], y1 = y + tr[5];
    cap[6] = raio;
    cap[5] = z1;
    cap[3] = x1;
    cap[4] = y1;
}

void ponto_baricentricas_triangulo(const float* tri, const float* p, float* u, float* v,
                                   float* w) noexcept {
    const float e1z = tri[5] - tri[2], e1x = tri[3] - tri[0], e1y = tri[4] - tri[1];
    const float e2x = tri[6] - tri[0], e2y = tri[7] - tri[1], e2z = tri[8] - tri[2];
    const float nx = e1y * e2z - e1z * e2y;
    const float ny = e1z * e2x - e1x * e2z;
    const float nz = e1x * e2y - e1y * e2x;
    const float area = std::sqrt((ny * ny + nx * nx) + nz * nz);
    if (!(area >= kEpsLen)) {
        *u = 1.0f;
        std::memset(w, 0, 4);
        std::memset(v, 0, 4);
        return;
    }
    const float inv = 1.0f / area;
    {
        const float bz = tri[5] - p[2], bx = tri[3] - p[0], by = tri[4] - p[1];
        const float cy = tri[7] - p[1], cz = tri[8] - p[2], cx = tri[6] - p[0];
        const float x = by * cz - bz * cy;
        const float y = bz * cx - bx * cz;
        const float z = bx * cy - by * cx;
        *u = std::sqrt((y * y + x * x) + z * z) * inv;
    }
    {  // rele v0, v2 e p depois de escrever *u
        const float cz = tri[8] - p[2], cy = tri[7] - p[1], cx = tri[6] - p[0];
        const float ay = tri[1] - p[1], az = tri[2] - p[2], ax = tri[0] - p[0];
        const float x = cy * az - cz * ay;
        const float y = cz * ax - cx * az;
        const float z = cx * ay - cy * ax;
        *v = std::sqrt((y * y + x * x) + z * z) * inv;
    }
    *u = mx_ss(*u, 0.0f);
    const float vv = mx_ss(*v, 0.0f);
    *v = vv;
    const float ww = mx_ss((1.0f - *u) - vv, 0.0f);
    *w = ww;
    const float s = std::fabs((*u + *v) + ww);
    if (s > 0.9700000286102295f && !(s >= 1.0299999713897705f)) return;
    const std::uint32_t terco = 0x3ea8f5c3u;
    std::memcpy(w, &terco, 4);
    std::memcpy(v, &terco, 4);
    std::memcpy(u, &terco, 4);
}

float area_triangulo(const float* tri) noexcept {
    const float e2x = tri[6] - tri[0], e2z = tri[8] - tri[2], e1z = tri[5] - tri[2];
    const float e1y = tri[4] - tri[1], e1x = tri[3] - tri[0], e2y = tri[7] - tri[1];
    const float ny = e2x * e1z - e2z * e1x;
    const float nx = e2z * e1y - e2y * e1z;
    const float nz = e2y * e1x - e2x * e1y;
    return std::sqrt((ny * ny + nx * nx) + nz * nz) * 0.5f;
}

void aabb_para_esfera(const float* aabb, float* esf) noexcept {
    copia(esf, aabb);
    copia(esf + 1, aabb + 1);
    copia(esf + 2, aabb + 2);
    const float hy = aabb[4], hx = aabb[3], hz = aabb[5];
    esf[3] = std::sqrt((hx * hx + hy * hy) + hz * hz) * kRaiz3;
}

void ret2d_empurra_para_dentro(float* r, const float* lim, float margem) noexcept {
    for (int i = 0; i < 2; i++) {
        float lo = r[i];
        const float a = (lo - lim[i]) - margem;
        if (!(a >= 0.0f)) {
            const float hi = r[2 + i];
            lo = lo - a;
            const float nhi = hi - a;
            r[i] = lo;
            r[2 + i] = nhi;
        }
        const float hi = r[2 + i];
        const float b = (hi - lim[2 + i]) + margem;
        if (b > 0.0f) {
            lo = lo - b;
            const float nhi = hi - b;
            r[i] = lo;
            r[2 + i] = nhi;
        }
    }
}

float ret2d_largura(const float* r) noexcept { return r[2] - r[0]; }
float ret2d_altura(const float* r) noexcept { return r[3] - r[1]; }

void ret2d_de_fracao(const float* frac, const float* base, float* r) noexcept {
    const float w = ret2d_largura(base), h = ret2d_altura(base);
    r[2] = w * frac[2] + base[0];
    r[3] = h * frac[3] + base[1];
    r[0] = w * frac[0] + base[0];
    r[1] = h * frac[1] + base[1];
}

void ret2d_de_fracao_int(const float* frac, const float* base, std::int32_t* r) noexcept {
    const float w = ret2d_largura(base), h = ret2d_altura(base);
    gi(r + 2, cvtt(w * frac[2] + base[0]));
    gi(r + 3, cvtt(h * frac[3] + base[1]));
    gi(r + 0, cvtt(w * frac[0] + base[0]));
    gi(r + 1, cvtt(h * frac[1] + base[1]));
}

void reti_de_fracao(const float* frac, const std::int32_t* base, std::int32_t* r) noexcept {
    // largura/altura convertidas como u32
    const float w = static_cast<float>(static_cast<std::uint32_t>(sub32(li(base + 2), li(base))));
    const float h =
        static_cast<float>(static_cast<std::uint32_t>(sub32(li(base + 3), li(base + 1))));
    std::int32_t v = cvtt(w * frac[2]);
    gi(r + 2, soma32(v, li(base)));
    v = cvtt(h * frac[3]);
    gi(r + 3, soma32(v, li(base + 1)));
    v = cvtt(w * frac[0]);
    gi(r + 0, soma32(v, li(base)));
    v = cvtt(h * frac[1]);
    gi(r + 1, soma32(v, li(base + 1)));
}

void reti_para_fracao(const std::int32_t* r, const float* base, float* frac) noexcept {
    const float w = ret2d_largura(base), h = ret2d_altura(base);
    float x0 = 0.0f;
    if (w >= kEpsLen) {
        const float inv = 1.0f / w;
        frac[2] = (static_cast<float>(li(r + 2)) - base[0]) * inv;
        x0 = (static_cast<float>(li(r)) - base[0]) * inv;
    } else {
        std::memset(frac + 2, 0, 4);
    }
    frac[0] = x0;
    if (h >= kEpsLen) {
        const float inv = 1.0f / h;
        frac[3] = (static_cast<float>(li(r + 3)) - base[1]) * inv;
        frac[1] = (static_cast<float>(li(r + 1)) - base[1]) * inv;
    } else {
        std::memset(frac + 3, 0, 4);
        frac[1] = 0.0f;
    }
}

void ret2d_para_fracao(const float* r, const float* base, float* frac) noexcept {
    const float w = ret2d_largura(base), h = ret2d_altura(base);
    float x0 = 0.0f;
    if (w >= kEpsLen) {
        const float a = r[2] - base[0];
        const float inv = 1.0f / w;
        frac[2] = a * inv;
        x0 = (r[0] - base[0]) * inv;
    } else {
        std::memset(frac + 2, 0, 4);
    }
    frac[0] = x0;
    if (h >= kEpsLen) {
        const float a = r[3] - base[1];
        const float inv = 1.0f / h;
        frac[3] = a * inv;
        frac[1] = (r[1] - base[1]) * inv;
    } else {
        std::memset(frac + 3, 0, 4);
        frac[1] = 0.0f;
    }
}

int grade_indice_celula(const std::int32_t* g, const float* xy) noexcept {
    const float x = xy[0];
    if (!(x >= 0.0f)) return -1;
    const float y = xy[1];
    if (!(y >= 0.0f)) return -1;
    const std::int32_t ix = cvtt(x * kGrade), iy = cvtt(y * kGrade);
    const std::int32_t w = li(g);
    if (ix >= w || iy >= li(g + 1)) return -1;
    return soma32(static_cast<std::int32_t>(static_cast<std::uint32_t>(w) *
                                            static_cast<std::uint32_t>(iy)),
                  ix);
}

void grade_celula_bloco(const std::int32_t* g, const float* xy, std::int32_t* ox,
                        std::int32_t* oy) noexcept {
    const float fx = xy[0] * kGrade;
    std::int32_t ix = cvtt(fx);
    if (!(fx >= 0.0f)) ix = sub32(ix, 1);
    const float fy = xy[1] * kGrade;
    std::int32_t iy = cvtt(fy);
    if (!(fy >= 0.0f)) iy = sub32(iy, 1);

    if (ix >= 0) {
        const std::int32_t q = sub32(ix / li(g), li(g + 4));
        gi(ox, q);
        const std::int32_t mx = li(g + 2);
        if (q > mx) gi(ox, mx);
    } else {
        gi(ox, -1);
    }
    if (iy >= 0) {
        const std::int32_t q = sub32(iy / li(g + 1), li(g + 5));
        gi(oy, q);
        const std::int32_t mx = li(g + 3);
        if (q > mx) gi(oy, mx);
    } else {
        gi(oy, -1);
    }
}

void acumula_layout(void* s, float escala) noexcept {
    char* b = static_cast<char*>(s);
    auto ler = [b](int o) {
        float v;
        std::memcpy(&v, b + o, 4);
        return v;
    };
    auto grava = [b](int o, float v) { std::memcpy(b + o, &v, 4); };
    auto ptr = [](const char* p) {
        char* r;
        std::memcpy(&r, p, sizeof r);
        return r;
    };

    const char* cab = ptr(b + 0x98);
    float acc = ler(0x50);
    for (const char* no = ptr(cab); no; no = ptr(no + 0x10)) {
        const char* obj = ptr(no);
        float v;
        std::memcpy(&v, obj + 0x50, 4);
        acc = acc + v;
    }
    const float esc = acc * escala;
    const float m5c = mx_ss(ler(0x5c), acc);
    const float f60 = ler(0x60);
    acc = acc + ler(0x68);
    const float m60 = mx_ss(f60, esc);
    grava(0x54, esc);
    const float f6c = esc + ler(0x6c);
    grava(0x5c, m5c);
    grava(0x50, 0.0f);
    grava(0x68, acc);
    grava(0x60, m60);
    const float f58 = ler(0x58);
    grava(0x6c, f6c);
    const float f70 = f58 + ler(0x70);
    const float m58 = mx_ss(f58, ler(0x64));
    grava(0x58, 0.0f);
    grava(0x70, f70);
    grava(0x64, m58);
}

}  // namespace d3priv
