// Contract and provenance: d3priv/col_a.hpp. Comparisons reproduce COMISS:
//   jae = (a >= b); jb = !(a >= b); ja = (a > b); jbe = !(a > b).
// MINSS a,b = a < b ? a : b ; MAXSS a,b = a > b ? a : b (NaN returns b).

#include "d3priv/col_a.hpp"
#include "d3priv/mov_b.hpp"  // raio_circulo_2d (0x140eaee20)

#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstring>

#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {

constexpr float kEps = 9.999999747378752e-05f;       // 0x14120b96c
constexpr float kUmEps = 1.000100016593933f;         // 0x14120b970
constexpr float kEpsLen = 9.999999974752427e-07f;    // 0x140fcd918
constexpr float kEpsLen2 = 9.999999960041972e-13f;   // 0x140fe8934

inline float mn_ss(float a, float b) noexcept { return a < b ? a : b; }
inline float mx_ss(float a, float b) noexcept { return a > b ? a : b; }

// 32-bit copy without going through an FP register (MOV eax)
inline void copia(float* d, const float* s) noexcept {
    std::uint32_t u;
    std::memcpy(&u, s, 4);
    std::memcpy(d, &u, 4);
}

// 0x140eafeb0 (helper of raio_aabb): one slab. e = center - origin.
int slab(float e, float d, float h, float& tmin, float& tmax) noexcept {
    if (std::fabs(d) > kEpsLen) {
        const float inv = 1.0f / d;
        const float t1 = (e - h) * inv;
        const float t2 = (e + h) * inv;
        const float lo = mn_ss(t1, t2);
        const float hi = mx_ss(t1, t2);
        if (lo > tmin) tmin = lo;
        if (!(hi >= tmax)) tmax = hi;
        if (!(tmax >= tmin)) return 0;
        if (!(tmax >= 0.0f)) return 0;
        return 1;
    }
    if (-e - h > 0.0f) return 0;
    return h - e >= 0.0f ? 1 : 0;
}

}  // namespace

int ponto_em_aabb(const float* aabb, const float* p) noexcept {
    for (int i = 0; i < 3; i++) {
        const float c = aabb[i], h = aabb[3 + i], x = p[i];
        if (!(x >= c - h)) return 0;
        if (x > h + c) return 0;
    }
    return 1;
}

int esfera_toca_aabb(const float* aabb, const float* esf) noexcept {
    float acc = 0.0f;
    for (int i = 0; i < 3; i++) {
        const float lo = aabb[i] - aabb[3 + i];
        const float hi = aabb[i] + aabb[3 + i];
        const float x = esf[i];
        float d;
        if (!(x >= lo)) d = x - lo;
        else if (x > hi) d = x - hi;
        else continue;
        acc = acc + d * d;
    }
    const float r2 = esf[3] * esf[3];
    return !(acc > r2) ? 1 : 0;  // SETBE: unordered = 1
}

int esfera_contem_esfera(const float* fora, const float* dentro) noexcept {
    const float d = fora[3] - dentro[3];
    const float x = dentro[0] - fora[0];
    const float y = dentro[1] - fora[1];
    const float z = dentro[2] - fora[2];
    if (!(d >= kEpsLen)) return 0;
    return d * d > (y * y + x * x) + z * z ? 1 : 0;
}

int ponto_em_frustum(const float* fr, const float* p) noexcept {
    const float z = p[2], x = p[0], y = p[1];
    for (int i = 5; i >= 0; i--) {
        const float* pl = fr + 4 * i;
        const float a = x * pl[0] + y * pl[1];
        const float b = z * pl[2] + pl[3];
        if (a + b > 0.0f) return 0;
    }
    return 1;
}

int esfera_em_frustum(const float* fr, const float* esf) noexcept {
    const float r = esf[3], z = esf[2], x = esf[0], y = esf[1];
    for (int i = 5; i >= 0; i--) {
        const float* pl = fr + 4 * i;
        const float a = y * pl[1] + x * pl[0];
        const float b = z * pl[2] + pl[3];
        if (a + b > r) return 0;
    }
    return 1;
}

int aabb_em_frustum(const float* fr, const float* aabb) noexcept {
    const float hx = aabb[3], hy = aabb[4], hz = aabb[5];
    const float cx = aabb[0], cy = aabb[1], cz = aabb[2];
    for (int i = 5; i >= 0; i--) {
        const float* pl = fr + 4 * i;
        const float nx = pl[0], ny = pl[1], nz = pl[2];
        const float x = cx + (nx >= 0.0f ? -hx : hx);
        const float y = cy + (ny >= 0.0f ? -hy : hy);
        const float z = cz + (nz >= 0.0f ? -hz : hz);
        const float xy = ny * y + nx * x;
        const float s = (z * nz + pl[3]) + xy;
        if (s > 0.0f) return 0;
    }
    return 1;
}

void aabb_para_min_max(const float* aabb, float* mn, float* mx) noexcept {
    const float zhi = aabb[2] + aabb[5], zlo = aabb[2] - aabb[5];
    const float yhi = aabb[1] + aabb[4], ylo = aabb[1] - aabb[4];
    const float xhi = aabb[0] + aabb[3], xlo = aabb[0] - aabb[3];
    const float miny = mn_ss(yhi, ylo), maxy = mx_ss(yhi, ylo);
    const float minx = mn_ss(xhi, xlo), maxx = mx_ss(xhi, xlo);
    mn[1] = miny;
    mn[0] = minx;
    const float minz = mn_ss(zhi, zlo), maxz = mx_ss(zhi, zlo);
    mn[2] = minz;
    mx[0] = maxx;
    mx[1] = maxy;
    mx[2] = maxz;
}

void aabb_cantos(const float* aabb, float* v) noexcept {
    const float z0 = aabb[2] - aabb[5];
    const float x0 = aabb[0] - aabb[3];
    const float y0 = aabb[1] - aabb[4];
    v[2] = z0;
    v[0] = x0;
    v[1] = y0;
    // rereads the box after the three writes
    const float hy = aabb[4];
    const float z1 = aabb[5] + aabb[2];
    const float x1 = aabb[0] + aabb[3];
    const float y1 = hy + aabb[1];
    v[4] = y0;
    v[23] = z1;
    v[5] = z0;
    v[22] = y1;
    v[21] = x1;
    v[3] = x1;
    v[7] = y1;
    v[9] = x1;
    v[10] = y1;
    v[6] = x0;
    v[8] = z0;
    v[11] = z0;
    copia(v + 14, v + 23);
    v[12] = x0;
    v[13] = y0;
    copia(v + 17, v + 23);
    v[15] = x1;
    v[16] = y0;
    float a, b;
    copia(&a, v + 23);
    copia(&b, v + 22);
    copia(v + 19, &b);
    copia(v + 20, &a);
    v[18] = x0;
}

int ret2d_intersecta(const float* a, const float* b, float* r) noexcept {
    const float x0 = mx_ss(a[0], b[0]);
    const float x1 = mn_ss(a[2], b[2]);
    const float y0 = mx_ss(a[1], b[1]);
    const float y1 = mn_ss(a[3], b[3]);
    if (r) {
        r[0] = x0;
        r[1] = y0;
        r[2] = x1;
        r[3] = y1;
    }
    if (x0 > x1 || y0 > y1) {
        if (r) std::memset(r, 0, 16);
        return 0;
    }
    return 1;
}

void plano_de_3_pontos(float* pl, const float* p0, const float* p1, const float* p2) noexcept {
    const float bz = p2[2] - p0[2], bx = p2[0] - p0[0];
    const float az = p1[2] - p0[2], ay = p1[1] - p0[1], ax = p1[0] - p0[0];
    const float by = p2[1] - p0[1];
    const float ny0 = bx * az - bz * ax;
    float nx = bz * ay - by * az;
    float ny = ny0;
    float nz = by * ax - bx * ay;
    pl[1] = ny;
    pl[0] = nx;
    pl[2] = nz;
    const float len = std::sqrt((ny * ny + nx * nx) + nz * nz);
    if (len > kEpsLen) {
        const float inv = 1.0f / len;
        nx = nx * inv;
        ny = ny * inv;
        nz = nz * inv;
        pl[0] = nx;
        pl[1] = ny;
        pl[2] = nz;
    }
    // rereads p0 after writing the normal
    const float d = (nx * p0[0] + ny * p0[1]) + nz * p0[2];
    pl[3] = -d;
}

int raio_plano(const float* raio, const float* pl, float* p, float* t) noexcept {
    const float ny = pl[1], nx = pl[0], nz = pl[2];
    const float num = (nx * raio[0] + ny * raio[1]) + (nz * raio[2] + pl[3]);
    const float den = (ny * raio[4] + nx * raio[3]) + nz * raio[5];
    const float k = -(num / den);
    *t = k;
    if (!(k >= 0.0f)) return 0;
    const float x = k * raio[3] + raio[0];
    const float y = k * raio[4] + raio[1];
    const float z = k * raio[5] + raio[2];
    p[0] = x;
    p[1] = y;
    p[2] = z;
    return 1;
}

int raio_esfera(const float* raio, const float* esf, float* t) noexcept {
    const float dy = esf[1] - raio[1], dz = esf[2] - raio[2], dx = esf[0] - raio[0];
    const float proj = (dy * raio[4] + dx * raio[3]) + dz * raio[5];
    const float d2 = (dx * dx + dy * dy) + dz * dz;
    const float r2 = esf[3] * esf[3];
    if (!(proj >= 0.0f) && d2 > r2) return 0;
    const float h = d2 - proj * proj;
    if (h > r2) return 0;
    const float sq = std::sqrt(r2 - h);
    const float k = d2 > r2 ? proj - sq : sq + proj;
    *t = mx_ss(k, 0.0f);
    return 1;
}

int raio_esfera_limitado(const float* raio, const float* esf, float* t, float* p) noexcept {
    const float y = raio[1] - esf[1], x = raio[0] - esf[0], z = raio[2] - esf[2];
    const float r2 = esf[3] * esf[3];
    if (!((y * y + x * x) + z * z > r2)) {  // origin inside
        *t = 0.0f;
        if (p) {
            copia(p, raio);
            copia(p + 1, raio + 1);
            copia(p + 2, raio + 2);
        }
        return 1;
    }
    if (!raio_esfera(raio, esf, t)) return 0;
    const float k = *t;
    if (k > raio[6]) return 0;
    if (p) {
        const float px = k * raio[3] + raio[0];
        const float py = k * raio[4] + raio[1];
        const float pz = k * raio[5] + raio[2];
        p[0] = px;
        p[1] = py;
        p[2] = pz;
    }
    return 1;
}

int raio_triangulo_uma_face(const float* raio, const float* tri, float* t) noexcept {
    const float v0y = tri[1], v0x = tri[0];
    const float e1z = tri[5] - tri[2];
    const float e2x = tri[6] - v0x, e2y = tri[7] - v0y, e2z = tri[8] - tri[2];
    const float e1x = tri[3] - v0x, e1y = tri[4] - v0y;
    const float dx = raio[3], dy = raio[4], dz = raio[5];

    const float px = e2z * dy - e2y * dz;
    const float py = e2x * dz - e2z * dx;
    const float pz = e2y * dx - e2x * dy;
    const float det = (py * e1y + px * e1x) + pz * e1z;
    if (!(det >= kEps)) return 0;

    const float sx = raio[0] - v0x, sz = raio[2] - tri[2], sy = raio[1] - v0y;
    const float u = (sy * py + sx * px) + sz * pz;
    if (!(u >= -kEps)) return 0;
    const float lim = det * kUmEps;
    if (u > lim) return 0;

    const float qx = sy * e1z - sz * e1y;
    const float qz = sx * e1y - sy * e1x;
    const float qy = sz * e1x - sx * e1z;
    const float v = (qx * dx + qy * dy) + qz * dz;
    if (!(v >= -kEps)) return 0;
    if (v + u > lim) return 0;

    const float num = (qy * e2y + qx * e2x) + qz * e2z;
    *t = num;
    if (!(num > -kEps)) return 0;
    *t = num / det;
    return 1;
}

int raio_triangulo_uma_face_ponto(const float* raio, const float* tri, float* t,
                                  float* ponto) noexcept {
    if (!raio_triangulo_uma_face(raio, tri, t)) return 0;
    const float lim = kEps + raio[6];
    const float d = *t;
    if (d >= lim) return 0;
    if (ponto) {
        const float x = d * raio[3] + raio[0];
        const float y = d * raio[4] + raio[1];
        const float z = d * raio[5] + raio[2];
        ponto[0] = x;
        ponto[1] = y;
        ponto[2] = z;
    }
    return 1;
}

int segmento_triangulo_uv(const float* seg, const float* tri, float* u, float* v) noexcept {
    const float v0x = tri[0], v0y = tri[1], v0z = tri[2];
    const float e1x = tri[3] - v0x, e1y = tri[4] - v0y, e1z = tri[5] - v0z;
    const float e2x = tri[6] - v0x, e2y = tri[7] - v0y, e2z = tri[8] - v0z;

    const float px = e2z * seg[4] - e2y * seg[5];
    const float py = e2x * seg[5] - e2z * seg[3];
    const float pz = e2y * seg[3] - e2x * seg[4];
    const float det = (py * e1y + px * e1x) + pz * e1z;
    if (!(std::fabs(det) >= kEpsLen)) return 0;

    const float sy = seg[1] - v0y, sx = seg[0] - v0x, sz = seg[2] - v0z;
    const float inv = 1.0f / det;
    const float a = ((sy * py + sx * px) + sz * pz) * inv;
    *u = a;
    if (!(a >= -kEps)) return 0;
    if (a > kEps + 1.0f) return 0;

    const float qx = e1z * sy - e1y * sz;
    const float qz = sx * e1y - sy * e1x;
    const float qy = e1x * sz - sx * e1z;
    // rereads the direction (and *u) after writing
    const float b = ((qx * seg[3] + qy * seg[4]) + qz * seg[5]) * inv;
    *v = b;
    if (!(b >= -kEps)) return 0;
    if (b + *u > kEps + 1.0f) return 0;

    const float d = ((qx * e2x + qy * e2y) + qz * e2z) * inv;
    return d > -kEps ? 1 : 0;
}

int raio_aabb(const float* raio, const float* aabb, float* t, float tmax) noexcept {
    const float ex = aabb[0] - raio[0];
    const float ey = aabb[1] - raio[1];
    const float ez = aabb[2] - raio[2];
    float tmin = -FLT_MAX;
    if (!slab(ex, raio[3], aabb[3], tmin, tmax)) return 0;
    if (!slab(ey, raio[4], aabb[4], tmin, tmax)) return 0;
    if (!slab(ez, raio[5], aabb[5], tmin, tmax)) return 0;
    const float k = tmin > kEpsLen ? tmin : tmax;
    *t = mx_ss(k, 0.0f);
    return 1;
}

int segmento_aabb(const float* raio, const float* aabb, float* t) noexcept {
    const float len = raio[6];
    float o[3], fim[3], lo[3], hi[3];
    for (int i = 0; i < 3; i++) {
        o[i] = raio[i];
        fim[i] = len * raio[3 + i] + o[i];
        lo[i] = aabb[i] - aabb[3 + i];
        hi[i] = aabb[3 + i] + aabb[i];
    }
    for (int i = 0; i < 3; i++) {
        if (!(o[i] >= lo[i]) && !(fim[i] >= lo[i])) return 0;
        if (o[i] > hi[i] && fim[i] > hi[i]) return 0;
    }
    if (ponto_em_aabb(aabb, raio)) return 1;
    bool dentro = true;
    for (int i = 0; i < 3; i++)
        if (!(fim[i] >= lo[i]) || fim[i] > hi[i]) {
            dentro = false;
            break;
        }
    if (dentro) return 1;
    return raio_aabb(raio, aabb, t, len) ? 1 : 0;
}

float* ponto_mais_proximo_capsula(const float* cap, float* r, const float* p) noexcept {
    const float bx = cap[3], by = cap[4];
    const float p0x = cap[0], p0y = cap[1], p0z = cap[2];
    float ax = bx - p0x, ay = by - p0y, az = cap[5] - p0z;
    const float len2 = (ay * ay + ax * ax) + az * az;

    if (!(len2 >= kEpsLen2)) {  // degenerate capsule: sphere at p0
        const float px = p[0], py = p[1], pz = p[2];
        float dx = px - p0x, dy = py - p0y, dz = pz - p0z;
        const float d2 = (dy * dy + dx * dx) + dz * dz;
        const float rad = cap[6];
        if (d2 >= rad * rad) {
            r[0] = px;
            r[1] = py;
            r[2] = pz;
            return r;
        }
        const float d = std::sqrt(d2);
        if (d > kEpsLen) {
            const float inv = 1.0f / d;
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        dx *= rad;
        dy *= rad;
        dz *= rad;
        dx += p0x;
        dy += p0y;
        dz += p0z;
        r[0] = dx;
        r[1] = dy;
        r[2] = dz;
        return r;
    }

    const float len = std::sqrt(len2);
    if (len > kEpsLen) {
        const float inv = 1.0f / len;
        ax *= inv;
        ay *= inv;
        az *= inv;
    }
    const float px = p[0], py = p[1], pz = p[2];
    float dx = px - p0x, dz = pz - p0z, dy = py - p0y;
    const float s1 = (dy * ay + dx * ax) + dz * az;
    float ex = px - bx, ey = py - by, ez = pz - cap[5];
    const float s2 = (ey * ay + ex * ax) + ez * az;
    const float rad = cap[6];
    float cx, cy, cz;  // center from which it projects

    if (!(s1 >= kEpsLen)) {  // p0 cap
        const float d2 = (dy * dy + dx * dx) + dz * dz;
        if (d2 >= rad * rad) goto fora;
        cx = p0x;
        cy = p0y;
        cz = cap[2];
    } else if (s2 > -kEpsLen) {  // p1 cap
        const float d2 = (ey * ey + ex * ex) + ez * ez;
        if (d2 >= rad * rad) goto fora;
        dx = ex;
        dy = ey;
        dz = ez;
        cx = cap[3];
        cy = cap[4];
        cz = cap[5];
    } else {  // body
        cx = ax * s1 + p0x;
        cy = ay * s1 + p0y;
        cz = az * s1 + cap[2];
        dx = px - cx;
        dy = py - cy;
        dz = pz - cz;
        const float d2 = (dy * dy + dx * dx) + dz * dz;
        if (d2 >= rad * rad) goto fora;
    }
    {
        const float d = std::sqrt((dy * dy + dx * dx) + dz * dz);
        if (d > kEpsLen) {
            const float inv = 1.0f / d;
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        dx *= rad;
        dy *= rad;
        dz *= rad;
        dx += cx;
        dy += cy;
        dz += cz;
        r[0] = dx;
        r[1] = dy;
        r[2] = dz;
        return r;
    }
fora:  // copies p interleaving read and write, like the original
    copia(r + 1, p + 1);
    copia(r + 2, p + 2);
    r[0] = px;
    return r;
}

int cilindro_toca_esfera(const float* cil, const float* esf) noexcept {
    float dy = esf[1] - cil[1];
    float dx = esf[0] - cil[0];
    const float topo = cil[2] + cil[3];
    const float z = esf[2];
    const float sr = esf[3];
    const float d2 = dx * dx + dy * dy;
    const float soma = sr + cil[4];
    if (d2 > soma * soma) return 0;
    if (z >= cil[2] && !(z > topo)) return 1;
    float d = std::sqrt(d2);
    if (d > kEpsLen) {
        const float inv = 1.0f / d;
        dx *= inv;
        dy *= inv;
    } else {
        d = 0.0f;
    }
    d = mn_ss(d, cil[4]);
    const float y = d * dy + cil[1];
    const float x = d * dx + cil[0];
    const float zc = z > topo ? topo : cil[2];
    const float ey = y - esf[1], ex = x - esf[0], ez = zc - z;
    return sr * sr >= (ey * ey + ex * ex) + ez * ez ? 1 : 0;
}

int raio_circulo_2d_limitado(const float* raio, const float* circ, float* t, float* p) noexcept {
    const float y = raio[1] - circ[1], x = raio[0] - circ[0];
    const float r2 = circ[2] * circ[2];
    if (!(y * y + x * x > r2)) {  // origin inside
        *t = 0.0f;
        if (p) {
            copia(p, raio);
            copia(p + 1, raio + 1);
        }
        return 1;
    }
    if (!raio_circulo_2d(raio, circ, t)) return 0;
    const float k = *t;
    if (k > raio[4]) return 0;
    if (p) {
        const float py = k * raio[3] + raio[1];
        const float px = k * raio[2] + raio[0];
        p[1] = py;
        p[0] = px;
    }
    return 1;
}

}  // namespace d3priv
