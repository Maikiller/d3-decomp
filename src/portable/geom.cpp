// Frente geom (0x8e0000-0x8fffff): ver include/d3priv/geom.hpp.
// Compilar sem contracao em FMA. Os `!(a >= b)` reproduzem comiss + salto (NaN incluido).
// Acessos a structs usam memcpy: campos podem se sobrepor.

#include "d3priv/geom.hpp"

#include <cmath>
#include <cstring>
#include <initializer_list>

#include "d3priv/col_b.hpp"   // obb_cantos (0x140eab670)
#include "d3priv/mov_a.hpp"   // quat_rotaciona_vec3 (0x14018c7b0)
#include "d3priv/rnd_b.hpp"   // raio_ret2d, raio_circulo_2d_t, rng_mwc, ...
#include "d3priv/util_a.hpp"  // segmento_cruza_triangulo_2d (0x1408f4d50)

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

constexpr float kEps = 9.999999974752427e-07f;    // 0x358637bd
constexpr float kEps2 = 9.999999960041972e-13f;   // 0x2b8cbccc
constexpr float kCone = -0.9612619876861572f;     // 0x14111c75c
constexpr float kConeE = -0.9961950182914734f;    // 0x14111c760
constexpr float kQuaseUm = 0.9999989867210388f;   // 0x141048f08

// maxss/minss: devolvem o 2o operando quando nao ordenado.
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

// normaliza (x, y) so quando o comprimento passa de eps
inline void normaliza2(float& x, float& y) noexcept {
    const float c = std::sqrt(y * y + x * x);
    if (c > kEps) {
        const float k = 1.0f / c;
        x = k * x;
        y = k * y;
    }
}

struct V2 { float x, y; };
// tabelas em .data (constantes na imagem): 0x14140d2d0, d2f8, d318, d338
constexpr float kD = 0.7071067690849304f;
constexpr V2 kEixo[5] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}};
constexpr V2 kPontaA[4] = {{0, 2.5f}, {0, 2.5f}, {0, -2.5f}, {0, -2.5f}};
constexpr V2 kPontaB[4] = {{2.5f, 0}, {-2.5f, 0}, {2.5f, 0}, {-2.5f, 0}};
constexpr V2 kNormal[4] = {{-kD, -kD}, {kD, -kD}, {-kD, kD}, {kD, kD}};

}  // namespace

// ---- geometria ----

std::int32_t circulo_contra_caixa_orientada(const void* a, const void* obj, const void* b,
                                            const float* pos, float raio, const float* w,
                                            std::int32_t cone, const float* v,
                                            std::int32_t cone_estreito, float escala, float dur,
                                            float* out) noexcept {
    const float c0 = ff(obj, 0xd8), c1y = ff(obj, 0xdc);
    const float e0 = ff(obj, 0x2e0), e4 = ff(obj, 0x2e4), e8 = ff(obj, 0x2e8), ec = ff(obj, 0x2ec);
    const float m0 = -e0, m4 = -e4, m8 = -e8;
    const float q[4] = {m0, m4, m8, ec};
    const float t[3] = {-ff(obj, 0x2f0), -ff(obj, 0x2f4), -ff(obj, 0x2f8)};
    float c[3], r[3];
    quat_rotaciona_vec3(q, c, t);
    float dx = c0 - pos[0];
    float dy = c1y - pos[1];
    const float v0 = v[0], v1 = v[1];
    const float o0 = out[0], o1 = out[1];
    quat_rotaciona_vec3(q, r, pos);
    const float circ[3] = {c[0] + r[0], c[1] + r[1], raio};
    float meia[2];
    std::memcpy(meia, static_cast<const u8*>(obj) + 0x2fc, 8);

    if (circulo_toca_ret_centrado(circ, meia)) {
        const float len = std::sqrt(o0 * o0 + o1 * o1);
        const float d2 = dy * dy + dx * dx;
        if (!(d2 > kEps2)) return 3;
        const float d = std::sqrt(d2);
        if (d > kEps) {
            const float k = 1.0f / d;
            dx *= k;
            dy *= k;
        }
        if (!(o1 * dy + o0 * dx > kEps)) return 3;
        const float m = -len;
        out[0] = m * dx;
        out[1] = m * dy;
        return 3;
    }

    const float nx = ff(b, 0x2c);
    const float ab34 = std::fabs(ff(b, 0x34));
    const float ny = ff(b, 0x30);
    float na = nx, nb = ny;
    if (ab34 > kEps) normaliza2(na, nb);

    const float a4 = ec * na - m8 * nb;
    const float a3 = m8 * na + ec * nb;
    const float a2 = m4 * nb + m0 * na;
    const float hx = raio + meia[0];
    const float hy = raio + meia[1];
    const float s1 = (m0 * a2 - m8 * a3) + ec * a4;
    const float s2 = (m4 * a2 + m8 * a4) + ec * a3;

    float p[2][4];
    float x30, x2c, x10, x13 = -hy;
    auto poe4 = [&p](int i, float f0, float f1, float f2, float f3) {
        p[i][0] = f0; p[i][1] = f1; p[i][2] = f2; p[i][3] = f3;
    };
    if (s1 >= 0.5f) {
        poe4(0, hx, hy + 0.5f, -hx, hy);
        poe4(1, hx, -hy - 0.5f, -hx, -hy);
        x30 = -hx; x2c = hy; x10 = -hx;
    } else if (!(s1 > -0.5f)) {
        poe4(0, -hx, hy + 0.5f, hx, hy);
        poe4(1, -hx, -hy - 0.5f, hx, -hy);
        x30 = hx; x2c = hy; x10 = hx;
    } else if (s2 >= 0.5f) {
        poe4(0, hx + 0.5f, hy, hx, -hy);
        poe4(1, -hx - 0.5f, hy, -hx, -hy);
        x30 = -hx; x2c = -hy; x10 = hx;
    } else {
        poe4(0, hx + 0.5f, -hy, hx, hy);
        poe4(1, -hx - 0.5f, -hy, -hx, hy);
        x30 = -hx; x2c = hy; x10 = hx; x13 = hy;
    }

    const float w0 = w[0], w1 = w[1];
    const float b4 = ec * w0 - w1 * m8;
    const float b3 = ec * w1 + w0 * m8;
    const float b2 = w1 * m4 + m0 * w0;
    const float px = ((m0 * b2 - b3 * m8) + ec * b4) + c[0];
    const float py = (b4 * m8 + b2 * m4) + (ec * b3 + c[1]);

    if (!(std::fabs(px) > hx) && !(std::fabs(py) > hy)) {
        const float len = std::sqrt(v1 * v1 + v0 * v0);
        float u0 = v0, u1 = v1;
        if (len > kEps) {
            const float k = 1.0f / len;
            u1 *= k;
            u0 = k * v0;
        }
        float g0 = nx, g1 = ny;
        if (ab34 > kEps) normaliza2(g0, g1);
        const float lim = cone_estreito ? kConeE : kCone;
        const float dot = g1 * u1 + g0 * u0;
        if (cone) {
            if (!(dot > lim)) return 0;
            if (dot >= -kEps) return 0;
        }
        const float b34 = ff(b, 0x34);
        const float d = v0 * nx + v1 * ny;
        const float z = -(b34 * d);
        float t0 = v0 - d * nx;
        float t1 = v1 - ny * d;
        const float l2 = (t1 * t1 + t0 * t0) + z * z;
        if (l2 > kEps2) {
            const float l = std::sqrt(l2);
            if (l > kEps) {
                const float k = 1.0f / l;
                t0 *= k;
                t1 *= k;
            }
            t0 *= escala;
            t1 *= escala;
        }
        const float x = (len * ff(b, 4) - 0.5f) / dur;
        float s = 0.0f;
        if (x >= 0.0f) s = minss(x, 1.0f);
        const float peso = (1.0f - s) * ff(a, 8);
        const i32 cheio = peso >= kQuaseUm ? 1 : 0;
        const float resto = 1.0f - peso;
        const float n0 = o0 * resto + peso * t0;
        const float n1 = o1 * resto + t1 * peso;
        out[0] = n0;
        out[1] = n1;
        return cheio;
    }

    const float a1 = (py - x2c) * (py - x2c) + (px - x10) * (px - x10);
    const float a2b = (py - x13) * (py - x13) + (px - x30) * (px - x30);
    const int i = a1 > a2b ? 1 : 0;
    const float f0 = ff(obj, 0x2f0), f4 = ff(obj, 0x2f4);
    for (int k = 0; k < 4; k += 2) {
        const float x = p[i][k], y = p[i][k + 1];
        const float t4 = ec * x - e8 * y;
        const float t3 = e8 * x + ec * y;
        const float t2 = e4 * y + e0 * x;
        p[i][k] = ((e0 * t2 - e8 * t3) + ec * t4) + f0;
        p[i][k + 1] = (e4 * t2 + e8 * t4) + (ec * t3 + f4);
    }
    float qx = p[i][0] - pos[0];
    float qy = p[i][1] - pos[1];
    out[0] = qx;
    out[1] = qy;
    if (qx * na + qy * nb >= 0.0f) return 3;
    qx *= nb;
    qy *= na;
    const float k = qx - qy;
    out[0] = k * nb;
    out[1] = -(k * na);
    return 3;
}

std::int32_t desliza_contra_plano_2d(const void* a, const void* b, const float* pos, float raio,
                                     std::int32_t cone_estreito, std::uint32_t n,
                                     std::int32_t cone, float dur, const float* v,
                                     float* out) noexcept {
    const float vx = v[0], vy = v[1];
    const float len = std::sqrt(vy * vy + vx * vx);
    float ux = vx, uy = vy;
    if (len > kEps) {
        const float k = 1.0f / len;
        ux = k * vx;
        uy = k * vy;
    }
    const float px = pos[0], py = pos[1];
    const float bx = ff(b, 0x20), by = ff(b, 0x24);
    float ny = ff(b, 0x30), nx = ff(b, 0x2c);
    const float folga = raio + 0.009999999776482582f;
    const float d = (py - by) * ny + (px - bx) * nx;
    if (!(d > folga)) {
        const float ax = (px + vx) - bx;
        const float ay = (py + vy) - by;
        const float pen = folga - (ax * nx + ay * ny);
        const float r0 = nx * pen + ax;
        const float r1 = ny * pen + ay;
        out[0] = r0;
        out[1] = r1;
        return 1;
    }
    if (std::fabs(ff(b, 0x34)) > kEps) normaliza2(nx, ny);
    const float dot = ny * uy + nx * ux;
    const float lim = cone_estreito ? kConeE : kCone;
    if (cone) {
        if (!(dot > lim)) return 0;
        if (dot >= -kEps) return 0;
    }
    const float fn = static_cast<float>(static_cast<std::int64_t>(n));
    const float qy = ny * dot;
    const float qx = nx * dot;
    float ry = uy - qy;
    float rx = ux - qx;
    const float inv = 1.0f / fn;
    float corte = raio + 0.5f;
    const float q2 = qy * qy + qx * qx;
    rx *= len;
    ry *= len;
    rx *= inv;
    ry *= inv;
    const float x = (std::sqrt(q2) * ff(b, 4) - corte) / dur;
    float s = 0.0f;
    if (x >= 0.0f) s = minss(x, 1.0f);
    const float peso = (1.0f - s) * ff(a, 8);
    const i32 cheio = peso >= kQuaseUm ? 1 : 0;
    const float resto = 1.0f - peso;
    rx *= peso;
    ry *= peso;
    const float n1 = ry + resto * out[1];
    const float n0 = rx + resto * out[0];
    out[1] = n1;
    out[0] = n0;
    return cheio;
}

void angulo_oscila(void* obj) noexcept {
    u32 flags = le<u32>(obj, 0x28);
    float a = 0.0f;
    if (flags & 8) {
        gr<u32>(obj, 0x28, flags & 0xfffffff7u);
    } else if (flags & 2) {
        if (flags & 4) {
            a = -0.39269909262657166f;
            flags &= 0xfffffffbu;
        } else {
            a = 0.39269909262657166f;
            flags |= 4;
        }
        gr<u32>(obj, 0x28, flags);
    } else {
        u32 s[2];
        std::memcpy(s, static_cast<u8*>(obj) + 4, 8);
        const u32 r = rng_mwc(s);
        std::memcpy(static_cast<u8*>(obj) + 4, s, 8);
        a = static_cast<float>(static_cast<std::int64_t>(r)) * 5.485942811134237e-10f -
            1.1780972480773926f;
    }
    a += ff(obj, 0xc);
    constexpr float kMin = -50.26548385620117f, kMax = 50.26548385620117f;
    constexpr float kTau = 6.2831854820251465f;
    float x = kMin;
    bool sobe = true;
    if (a >= kMin) {
        x = minss(a, kMax);
        sobe = !(x >= 0.0f);
    }
    if (sobe) {
        do x += kTau;
        while (!(x >= 0.0f));
    }
    if (x > kTau) {
        do x += -kTau;
        while (x > kTau);
    }
    gr<float>(obj, 0x34, x);
}

std::int32_t circulo_varre_ret2d(const float* circ, const float* delta, float comp,
                                 const float* dir, const float* mn, const float* mx,
                                 std::uint16_t mask, float* t, float* out) noexcept {
    const float raio = circ[2];
    const float emn[2] = {mn[0] - raio, mn[1] - raio};
    const float emx[2] = {raio + mx[0], raio + mx[1]};
    const float centro[2] = {circ[0], circ[1]};
    const float d[2] = {delta[0], delta[1]};
    float hit[2];
    const i32 r = raio_ret2d(centro, d, emn, emx, t, hit);
    if (!r) return 0;
    if (!(1.0f >= *t)) return 0;
    const float hx = hit[0], hy = hit[1];
    u32 ce = 0, cd = 0;
    if (!(hx >= mn[0])) ce = 1;
    else if (hx > mx[0]) cd = 1;
    if (!(hy >= mn[1])) ce |= 2;
    else if (hy > mx[1]) cd |= 2;

    auto quina = [&](float qx, float qy, float qr) -> i32 {
        const float c[3] = {qx, qy, qr};
        float tl;
        if (!raio_circulo_2d_t(circ, dir, c, &tl)) return 0;
        if (tl > comp) return 0;
        tl = comp > kEps ? tl / comp : 0.0f;
        out[0] = qx;
        out[1] = qy;
        *t = tl;
        return 9;
    };

    if ((cd | ce) == 3 && !((mask >> (cd + 12)) & 1)) {
        const float rr = circ[2];
        const float qx = (cd & 1) ? mx[0] : mn[0];
        const float qy = (cd & 2) ? mx[1] : mn[1];
        return quina(qx, qy, rr);
    }

    const float rr = circ[2];
    int lado = 0;
    float x = 0, y = 0;
    for (; lado < 4; lado++) {
        if (!((mask >> (lado + 12)) & 1)) continue;
        x = (lado & 1) ? mx[0] : mn[0];
        y = (lado & 2) ? mx[1] : mn[1];
        const float s0 = (lado & 1) ? 2.5f : rr;
        const float s1 = (lado & 2) ? 2.5f : rr;
        const int inv = lado ^ 3;
        const float s2 = (inv & 1) ? 2.5f : rr;
        const float s3 = (inv & 2) ? 2.5f : rr;
        if (hx >= x - s0 && !(hx > s2 + x) && hy >= y - s1 && !(hy > s3 + y)) break;
    }
    if (lado == 4) {
        const float n0 = kEixo[r].x * rr + hx;
        const float n1 = kEixo[r].y * rr + hy;
        out[0] = n0;
        out[1] = n1;
        return r;
    }
    const float ax = x + kPontaA[lado].x, ay = y + kPontaA[lado].y;
    const float bx = x + kPontaB[lado].x, by = y + kPontaB[lado].y;
    const float nx = kNormal[lado].x, ny = kNormal[lado].y;
    float cx = circ[0], cy = circ[1];
    const float dist = (nx * cx + ny * cy) - (ny * ay + nx * ax);
    float tl, k;
    if (!(std::fabs(dist) > rr)) {
        tl = 0.0f;
        k = dist > 0.0f ? rr : -rr;
    } else {
        const float dx = delta[0], dy = delta[1];
        const float vel = nx * dx + ny * dy;
        if (vel * dist >= 0.0f) return 0;
        k = dist > 0.0f ? rr : -rr;
        tl = (k - dist) / vel;
        if (!(tl >= 0.0f)) return 0;
        if (tl > 1.0f) return 0;
        const float ny2 = dy * tl + cy;
        const float nx2 = dx * tl + cx;
        cy = ny2;
        cx = nx2;
    }
    const float ex = bx - ax;
    const float ey = by - ay;
    const float dot = (cy - ay) * ey + (cx - ax) * ex;
    if (!(dot > 0.0f)) return quina(ax, ay, rr);
    const float l2 = ey * ey + ex * ex;
    if (dot >= l2) return quina(bx, by, rr);
    out[0] = cx - nx * k;
    out[1] = cy - ny * k;
    *t = tl;
    return lado + 5;
}

std::int32_t segmento_ret2d(const float* o, const float* d, const float* mn, const float* mx,
                            float* t, float* out) noexcept {
    const float co[2] = {o[0], o[1]}, cd[2] = {d[0], d[1]};
    const float cn[2] = {mn[0], mn[1]}, cx[2] = {mx[0], mx[1]};
    const i32 r = raio_ret2d(co, cd, cn, cx, t, out);
    if (!r) return 0;
    return 1.0f >= *t ? r : 0;
}

std::int32_t segmento_ret2d_lados(const float* o, const float* d, const float* mn,
                                  const float* mx, std::uint16_t mask, float* t,
                                  float* out) noexcept {
    i32 r = segmento_ret2d(o, d, mn, mx, t, out);
    if (!r) return 0;
    for (int lado = 0; lado < 4; lado++) {
        if (!((mask >> (lado + 12)) & 1)) continue;
        const float x = (lado & 1) ? mx[0] : mn[0];
        const float y = (lado & 2) ? mx[1] : mn[1];
        const float s0 = (lado & 1) ? 2.5f : 0.0f;
        const float s1 = (lado & 2) ? 2.5f : 0.0f;
        const int inv = lado ^ 3;
        const float s2 = (inv & 1) ? 2.5f : 0.0f;
        const float s3 = (inv & 2) ? 2.5f : 0.0f;
        const float hx = out[0];
        if (!(hx >= x - s0) || hx > x + s2) continue;
        const float hy = out[1];
        if (!(hy >= y - s1) || hy > s3 + y) continue;
        const float a[2] = {x + kPontaA[lado].x, y + kPontaA[lado].y};
        const float b[2] = {x + kPontaB[lado].x, y + kPontaB[lado].y};
        const float fim[2] = {o[0] + d[0], d[1] + o[1]};
        r = 0;
        if (segmento_cruza_triangulo_2d(o, fim, a, b, t)) {
            const float k = *t;
            const float n1 = k * d[1] + o[1];
            const float n0 = k * d[0] + o[0];
            out[1] = n1;
            out[0] = n0;
            r = lado + 5;
        }
        break;
    }
    return r;
}

void obb_aabb(float* out, const float* obb) noexcept {
    float v[24];
    obb_cantos(obb, v);
    constexpr float kFlt = 3.4028234663852886e+38f;
    float mn[3], mxv[3];
    for (int k = 0; k < 3; k++) {
        mn[k] = minss(v[k], kFlt);
        mxv[k] = maxss(v[k], -kFlt);
        for (int i = 1; i < 8; i++) {
            mn[k] = minss(mn[k], v[3 * i + k]);
            mxv[k] = maxss(mxv[k], v[3 * i + k]);
        }
    }
    float c[3];
    for (int k = 0; k < 3; k++) c[k] = (mxv[k] + mn[k]) * 0.5f;
    for (int k = 0; k < 3; k++) {
        out[k] = c[k];
        out[3 + k] = std::fabs(mxv[k] - c[k]);
    }
}

// ---- conteineres ----

std::uint8_t* slots_proximo(const void* c, std::uint16_t* idx, std::uint8_t** cur) noexcept {
    if (le<u16>(idx, 0) == 0xffff) {
        gr<u16>(idx, 0, 0);
        gr<u64>(cur, 0, le<u64>(c, 0x120));
    } else {
        gr<u64>(cur, 0, le<u64>(cur, 0) + 0x28);
        gr<u16>(idx, 0, static_cast<u16>(le<u16>(idx, 0) + 1));
    }
    const u16 n = le<u16>(c, 0x108);
    if (n == 0xffff || le<u16>(idx, 0) > n) return nullptr;
    for (;;) {
        u8* p = le<u8*>(cur, 0);
        if (le<i32>(p, 0) != -1) return p;
        gr<u8*>(cur, 0, p + 0x28);
        gr<u16>(idx, 0, static_cast<u16>(le<u16>(idx, 0) + 1));
        if (le<u16>(idx, 0) > le<u16>(c, 0x108)) return nullptr;
    }
}

std::uint8_t* slots_proximo_it(const void* c, void* it) noexcept {
    return slots_proximo(c, static_cast<u16*>(it),
                         reinterpret_cast<u8**>(static_cast<u8*>(it) + 8));
}

std::int32_t arvore_tem_chave(std::int32_t chave, const void* obj) noexcept {
    const u8* f = le<const u8*>(obj, 0x18);
    while (f) {
        const u8* n = le<const u8*>(f, 0x118);
        f = le<const u8*>(f, 0x170);
        for (; n; n = le<const u8*>(n, 0x10))
            if (le<i32>(n, 0) == chave) return 1;
    }
    return 0;
}

// ---- zeradores / campos ----

namespace {
inline void z64(void* p, std::initializer_list<std::size_t> os) noexcept {
    for (std::size_t o : os) gr<u64>(p, o, 0);
}
inline void z32(void* p, std::size_t o) noexcept { gr<u32>(p, o, 0); }
}  // namespace

void zera_8e1120(void* p) noexcept { z64(p, {0x10, 0x18, 0x38}); }
void zera_8e1130(void* p) noexcept {
    z64(p, {0x10, 0x18, 0x20, 0x40, 0x60});
    z32(p, 0x90);
    z64(p, {0x80, 0x88, 0x98, 0xa0, 0xa8});
    gr<u8>(p, 0x94, 0);
    z64(p, {0xc8});
}
void marca_bit1_8e7ad0(void* p) noexcept { gr<u32>(p, 0x28, le<u32>(p, 0x28) | 2); }
void zera_8ed860(void* p) noexcept {
    z64(p, {0x10, 0x18, 0x20});
    z32(p, 0x40);
}
void zera_8ed880(void* p) noexcept {
    z64(p, {0x10, 0x18, 0x20, 0x28, 0x30});
    z32(p, 0x58);
    z64(p, {0x38});
}
void zera_8ed8a0(void* p) noexcept { z64(p, {0x10, 0x20, 0x18, 0x28}); }
void zera_8ed8c0(void* p) noexcept {
    z64(p, {0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x40, 0x48});
    z32(p, 0x68);
}
void zera_8f2f50(void* p) noexcept {
    z64(p, {0x10});
    z32(p, 0x28);
    z64(p, {0x18, 0x20});
}
void zera_8f2f70(void* p) noexcept {
    z64(p, {0x10, 0x18, 0x20, 0x28});
    gr<u16>(p, 0x38, 0);
    z64(p, {0x30});
    gr<u8>(p, 0x3a, 0);
}

void* texto_fixo_inicia(void* p) noexcept {
    gr<void*>(p, 8, static_cast<u8*>(p) + 0x10);
    gr<u64>(p, 0, 0x400);
    z64(p, {0x410});
    gr<u8>(le<void*>(p, 8), 0, 0);
    z32(p, 0x418);
    z64(p, {0x420});
    return p;
}
void grava_u32_indireto(void* p, std::uint32_t v) noexcept { gr<u32>(le<void*>(p, 0x10), 0, v); }
std::uint64_t le_u64_60(const void* p) noexcept { return le<u64>(p, 0x60); }
std::uint32_t constante_250() noexcept { return 0xfa; }
std::uint64_t le_u64_30(const void* p) noexcept { return le<u64>(p, 0x30); }
void inicia_8f51a0(void* p) noexcept {
    gr<u32>(p, 0x1c, 0x20201);
    z64(p, {0});
    z32(p, 8);
    z64(p, {0x10});
    z32(p, 0x18);
    z64(p, {0x20});
    gr<u32>(p, 0x28, 0x600df00d);
}
std::uint8_t tem_bits_23(const void* p) noexcept { return (le<u32>(p, 0x10) & 0x23) == 0x23; }
void inicia_8f6670(void* p) noexcept {
    gr<u32>(p, 0x1c, 0xffffffffu);
    z64(p, {0x14, 0x20});
    gr<u8>(p, 0x38, 0);
    z32(p, 0x10);
}
void* inicia_8f6bf0(void* p, std::uint32_t a, std::uint32_t b, std::uint64_t c) noexcept {
    gr<u32>(p, 8, a);
    gr<u64>(p, 0, 0x1410dd858ull);
    gr<u32>(p, 0xc, b);
    gr<u64>(p, 0x10, c);
    return p;
}
void* inicia_8f6c10(void* p) noexcept {
    gr<u64>(p, 8, ~0ull);
    gr<u64>(p, 0, 0x1410dd858ull);
    gr<u64>(p, 0x10, 0x14105f660ull);
    return p;
}
void copia_vec3_raio30(const void* src, void* dst) noexcept {
    gr<u32>(dst, 0, le<u32>(src, 0x10));
    gr<u32>(dst, 4, le<u32>(src, 0x14));
    gr<u32>(dst, 8, le<u32>(src, 0x18));
    gr<u32>(dst, 0xc, 0x41f00000u);
}

// ---- construtores ----

namespace {
inline void base(void* p, u64 vtable) noexcept {
    gr<u64>(p, 0, vtable);
    gr<u64>(p, 8, 0);
}
}  // namespace

void* constroi_8e8cd0(void* p) noexcept {
    base(p, 0x14111cb68ull);
    for (std::size_t o = 0x18; o <= 0x60; o += 0x18) {
        z64(p, {o, o + 8});
        z32(p, o + 0x10);
    }
    z64(p, {0x10});
    return p;
}
void* constroi_8e8da0(void* p) noexcept {
    base(p, 0x14111c8e8ull);
    z64(p, {0x28, 0x30});
    z32(p, 0x38);
    zera_8ed860(p);
    return p;
}
void* constroi_8e8e00(void* p) noexcept {
    base(p, 0x14111c848ull);
    z64(p, {0x10, 0x18, 0x20, 0x28});
    return p;
}
void* constroi_8e8e50(void* p) noexcept {
    base(p, 0x14111ca28ull);
    z64(p, {0x40, 0x48});
    z32(p, 0x50);
    zera_8ed880(p);
    return p;
}
void* constroi_8e8eb0(void* p) noexcept {
    base(p, 0x14111c988ull);
    z64(p, {0x30, 0x38});
    z32(p, 0x40);
    zera_8ed8a0(p);
    return p;
}
void* constroi_8e8f10(void* p) noexcept {
    base(p, 0x14111cac8ull);
    z64(p, {0x50, 0x58});
    z32(p, 0x60);
    zera_8ed8c0(p);
    return p;
}
void* constroi_8ee440(void* p) noexcept {
    base(p, 0x14111d358ull);
    z64(p, {0x14});
    z32(p, 0x1c);
    z32(p, 0x10);
    return p;
}
void* constroi_8ee490(void* p) noexcept {
    base(p, 0x14111d3f8ull);
    z64(p, {0x20, 0x28});
    z32(p, 0x30);
    z64(p, {0x10, 0x18});
    return p;
}
void* constroi_8ef7a0(void* p) noexcept {
    base(p, 0x14111d800ull);
    z64(p, {0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x40, 0x48});
    return p;
}
void* constroi_8ef7f0(void* p) noexcept {
    base(p, 0x14111d8a0ull);
    zera_8f2f50(p);
    return p;
}
void* constroi_8ef840(void* p) noexcept {
    base(p, 0x14111d620ull);
    zera_8f2f70(p);
    return p;
}
void* constroi_8ef890(void* p) noexcept {
    base(p, 0x14111d6c0ull);
    z64(p, {0x18, 0x20});
    z32(p, 0x28);
    z64(p, {0x10});
    return p;
}
void* constroi_8f52c0(void* p) noexcept {
    base(p, 0x14111e0c0ull);
    z64(p, {0x28, 0x30});
    inicia_8f6670(p);
    return p;
}
void* constroi_8f5320(void* p) noexcept {
    base(p, 0x14111e160ull);
    z64(p, {0x18, 0x20});
    z32(p, 0x28);
    z64(p, {0x10, 0x30});
    return p;
}
void* constroi_8fd4a0(void* p, std::int32_t tipo) noexcept {
    base(p, 0x1411268d0ull);
    z64(p, {0x10, 0x18, 0x20});
    const u32 f = le<u32>(p, 0x10);
    gr<u64>(p, 0x18, static_cast<u64>(static_cast<std::int64_t>(tipo)) << 56);
    gr<u32>(p, 0x10, f | 3);
    z64(p, {0x20});
    return p;
}

// ---- variante ----

void variante_grava(std::int32_t tipo, std::uint64_t val, std::uint64_t extra,
                    void* dst) noexcept {
    gr<u32>(dst, 0x10, le<u32>(dst, 0x10) | 3);
    gr<u64>(dst, 0x20, extra);
    gr<u64>(dst, 0x18, (static_cast<u64>(static_cast<std::int64_t>(tipo)) << 56) |
                           (val & 0x00ffffffffffffffull));
}
std::uint8_t variante_para_tipo1(const void* src, void* dst) noexcept {
    variante_grava(1, 0, le<u32>(src, 0x18), dst);
    return 1;
}
std::uint32_t variante_tipo(const void* v) noexcept {
    return static_cast<u32>(le<u64>(v, 0x18) >> 56);
}
std::uint8_t variante_vazia(const void* v) noexcept {
    if (le<u64>(v, 0x20) == 0 && !(le<u64>(v, 0x18) & 0x00ffffffffffffffull)) return 1;
    return variante_tipo(v) == 0;
}
std::uint8_t ref32_valida(const void* v) noexcept {
    const u32 t = le<u32>(v, 0x20);
    return !(t & 0xffffff00u) && t && le<u32>(v, 0x1c) && le<u32>(v, 0x18);
}
std::uint8_t ref64_valida(const void* v) noexcept {
    const u32 t = le<u32>(v, 0x24);
    return !(t & 0xffffff00u) && t && le<u32>(v, 0x20) && le<u64>(v, 0x18);
}
std::uint8_t variante_le_tipo1(const void* src, void* dst) noexcept {
    if (variante_vazia(src)) return 0;
    const u32 e = le<u32>(src, 0x20);
    gr<u32>(dst, 0x10, le<u32>(dst, 0x10) | 1);
    gr<u32>(dst, 0x18, e);
    return variante_tipo(src) == 1;
}
std::uint8_t variante_para_tipo2(const void* src, void* dst) noexcept {
    if (!ref32_valida(src)) return 0;
    const u64 val = (static_cast<u64>(le<u32>(src, 0x20)) << 32) | le<u32>(src, 0x1c);
    variante_grava(2, val, le<u32>(src, 0x18), dst);
    return 1;
}
std::uint8_t variante_le_tipo2(const void* src, void* dst) noexcept {
    if (variante_vazia(src)) return 0;
    const u64 q = le<u64>(src, 0x18);
    const u32 e = le<u32>(src, 0x20);
    gr<u32>(dst, 0x10, le<u32>(dst, 0x10) | 7);
    gr<u32>(dst, 0x18, e);
    gr<u32>(dst, 0x20, static_cast<u32>((q >> 32) & 0xff));
    gr<u32>(dst, 0x1c, static_cast<u32>(q));
    if (!ref32_valida(dst)) return 0;
    return (q >> 56) == 2;
}
std::uint8_t variante_le_tipo2_64(const void* src, void* dst) noexcept {
    if (variante_vazia(src)) return 0;
    const u64 e = le<u64>(src, 0x20);
    const u64 q = le<u64>(src, 0x18);
    gr<u32>(dst, 0x10, le<u32>(dst, 0x10) | 7);
    gr<u64>(dst, 0x18, e);
    gr<u32>(dst, 0x24, static_cast<u32>((q >> 32) & 0xff));
    gr<u32>(dst, 0x20, static_cast<u32>(q));
    if (!ref64_valida(dst)) return 0;
    return (q >> 56) == 2;
}
std::uint8_t campo18_se_bit1(const void* v, std::uint64_t* out) noexcept {
    if (!v || !((le<u32>(v, 0x10) >> 1) & 1)) return 0;
    gr<u64>(out, 0, le<u64>(v, 0x18));
    return 1;
}
std::uint8_t campo18_se_tipo2(const void* v, std::uint64_t* out) noexcept {
    if (!v || le<u32>(v, 0x20) != 2) return 0;
    gr<u64>(out, 0, le<u64>(v, 0x18));
    return 1;
}
std::uint8_t campo48_se_bit7(const void* v, std::uint64_t* out) noexcept {
    if (!v || !((le<u32>(v, 0x10) >> 7) & 1)) return 0;
    gr<u64>(out, 0, le<u64>(v, 0x48));
    return 1;
}
std::uint8_t campo18_se_tipo6(const void* v, std::uint64_t* out) noexcept {
    if (!v || le<u32>(v, 0x20) != 6) return 0;
    gr<u64>(out, 0, le<u64>(v, 0x18));
    return 1;
}

}  // namespace d3priv
