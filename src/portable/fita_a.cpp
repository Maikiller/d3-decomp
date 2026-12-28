// PURE-CORE batch 2: see include/d3priv/fita_a.hpp. Compile with -ffp-contract=off.
// The order of the float operations and the read/write order follow the assembly.
#include "d3priv/fita_a.hpp"

#include "core_apoio.hpp"
#include "d3priv/mov_a.hpp"   // quat_rotaciona_vec3 (18c7b0)
#include "d3priv/util_b.hpp"  // fita_emite_vertices (5d0e50)

#include <cmath>

namespace d3priv {
using namespace core;
namespace {

constexpr float kEps = 1e-6f;
constexpr u32 kPreto = 0xff000000u;

void move_vertice(u8* v, const float* xf, float peso) noexcept {
    const float x = F(v, 0), y = F(v, 4), z = F(v, 8), s = xf[7];
    const float e[3] = {x * s, y * s, z * s};
    float r[3];
    quat_rotaciona_vec3(xf, r, e);
    W(v, 0, ((r[0] + xf[4]) - x) * peso + x);
    W(v, 4, ((r[1] + xf[5]) - y) * peso + y);
    W(v, 8, ((r[2] + xf[6]) - z) * peso + z);
}

// Window [0.5 - t, 0.5 - m) U (0.5 + m, 0.5 + t), m = max(t - 0.5, 0)
struct Janela {
    float t, ini, m;
    explicit Janela(float x) noexcept : t(x), ini(0.5f - x), m(maxs(x - 0.5f, 0.0f)) {}
    bool dentro(float x) const noexcept {
        if (x > ini && !(x >= 0.5f - m)) return true;
        return x > m + 0.5f && !(x >= t + 0.5f);
    }
};
void soma_rgb(u8* p, const void* cor) noexcept {
    for (int c = 0; c < 3; c++) {
        const u32 s = static_cast<u32>(le<u8>(cor, 0xc + c)) + p[c];
        p[c] = static_cast<u8>(s < 0xff ? s : 0xff);
    }
}

constexpr u16 kGrade[156] = {
    0x1,0x102,0x103,0x104,0x105,0x106,0x107,0x108,0x109,0x10a,0x10b,0xffff,0xffff,0x10e,0x201,0x202,
    0x203,0x204,0x205,0x206,0x207,0x208,0x209,0x20a,0x20b,0xffff,0xffff,0x30e,0x501,0x302,0x303,0x304,
    0x305,0x306,0x307,0x308,0x309,0x30a,0xffff,0xffff,0xffff,0x401,0xffff,0x403,0x404,0x405,0x406,0x407,
    0x408,0x409,0xffff,0x514,0xffff,0x40e,0x114,0xffff,0x507,0x301,0x3,0x4,0x5,0x6,0x7,0x8,
    0x9,0xa,0xb,0xc,0x112,0x10,0x212,0x213,0x214,0x115,0x312,0x313,0x314,0x215,0x412,0x413,
    0x414,0x513,0xffff,0xffff,0xd,0xe,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,
    0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0x415,0x50e,0xffff,0xffff,0xffff,0xffff,0xffff,
    0xffff,0xffff,0xffff,0x113,0xf,0x50d,0x11,0x110,0x410,0x111,0x50f,0x511,0x210,0x510,0x211,0x10f,
    0x20f,0x502,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,
    0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff};
constexpr u8 kTecla[156] = {
    1,14,15,16,17,18,19,20,21,22,23,0,0,87,25,26,27,28,29,30,31,32,33,34,35,0,0,83,61,38,39,40,41,42,43,44,
    45,46,0,0,0,49,0,51,52,53,54,55,56,57,0,120,0,91,105,0,65,37,2,3,4,5,6,7,8,9,10,11,103,75,109,110,
    111,106,113,114,115,107,116,117,118,119,0,0,12,73,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,108,92,0,
    0,0,0,0,0,0,0,104,74,69,76,78,93,79,94,96,89,95,90,77,88,62};
constexpr u16 kEventos[135] = {
    1,2,4,5,6,27,7,8,9,10,11,13,14,15,26,28,29,16,31,17,18,19,21,22,25,30,32,33,34,101,109,104,106,111,105,
    102,103,110,108,112,522,201,206,207,208,209,213,215,216,217,210,211,212,401,411,416,405,406,410,412,413,
    414,415,407,408,404,417,301,302,403,304,601,602,603,604,605,501,505,521,506,507,550,508,509,510,511,512,
    513,514,516,517,518,519,520,523,524,525,526,527,528,529,530,531,551,3001,3002,200,3003,3100,3200,3300,
    9999,504,700,701,702,703,704,705,710,711,712,740,741,742,743,744,745,760,761,762,763,764,765,713};

template <i64 Chave>
void* hash_procura(void* out, void* it, const void* fim, const void* chave) noexcept {
    const void* const alvo = le<const void*>(fim);
    const void* no = le<const void*>(it);
    while (no != alvo) {
        if (chave_variante_igual(desl(no, Chave), chave)) break;
        if (no != nullptr) {
            no = le<const void*>(no);
            gr(it, 0, no);
        }
        if (no == nullptr) {
            const u64 ult = le<u64>(it, 0x10);
            u64 b = le<u64>(it, 8) + 8;
            gr<u64>(it, 8, b);
            while (b < ult) {
                no = le<const void*>(reinterpret_cast<const void*>(b));
                gr(it, 0, no);
                if (no != nullptr) break;
                b += 8;
                gr<u64>(it, 8, b);
            }
        }
    }
    std::memmove(out, it, 24);
    return out;
}

}  // namespace

// ---- ribbon ----
void fita_move_vertices(const void* f, void* verts, const float* xf, float peso) noexcept {
    for (i64 i = le<i32>(f, 0x48); i <= le<i32>(f, 0x4c); i++) move_vertice(desl(verts, i * 0x54), xf, peso);
}
void fita_move_vertices_zera(const void* f, void* verts, const float* xf, float peso,
                             i32 anexo) noexcept {
    for (i64 i = le<i32>(f, 0x48); i <= le<i32>(f, 0x4c); i++) {
        u8* v = desl(verts, i * 0x54);
        if (le<i32>(v, 0x40) != anexo) continue;
        move_vertice(v, xf, peso);
        gr<u64>(v, 0x24, 0);
        gr<u32>(v, 0x2c, 0);
    }
}
void fita_move_vertices_anexo(const void* f, void* verts, const float* xf, float peso,
                              i32 anexo) noexcept {
    for (i64 i = le<i32>(f, 0x48); i <= le<i32>(f, 0x4c); i++) {
        u8* v = desl(verts, i * 0x54);
        if (le<i32>(v, 0x40) == anexo) move_vertice(v, xf, peso);
    }
}
void fita_recalcula_normais(const void* f, void* const* m) noexcept {
    u8* const verts = static_cast<u8*>(*m);
    for (i64 i = le<i32>(f, 0x40); i < le<i32>(f, 0); i++) {
        gr<u64>(verts, i * 0x54 + 0xc, 0);
        gr<u32>(verts, i * 0x54 + 0x14, 0);
    }
    for (i64 i = 0; i < le<i32>(f, 4); i++) {
        u8* t = le<u8*>(f, 8) + i * 0x1c;
        u8* v[3];
        for (int k = 0; k < 3; k++) v[k] = verts + static_cast<i64>(le<i32>(t, 0x10 + 4 * k)) * 0x54;
        const float ux = F(v[1], 0) - F(v[0], 0), uy = F(v[1], 4) - F(v[0], 4), uz = F(v[1], 8) - F(v[0], 8);
        const float wx = F(v[2], 0) - F(v[0], 0), wy = F(v[2], 4) - F(v[0], 4), wz = F(v[2], 8) - F(v[0], 8);
        float nx = wz * uy - wy * uz;
        float ny = wx * uz - wz * ux;
        float nz = wy * ux - wx * uy;
        const float len = std::sqrt((ny * ny + nx * nx) + nz * nz);
        if (len > kEps) {
            const float k = 1.0f / len;
            nx *= k;
            ny *= k;
            nz *= k;
        }
        W(t, 0, nx);
        W(t, 4, ny);
        W(t, 8, nz);
        for (int k = 0; k < 3; k++) {
            if (le<i32>(t, 0x10 + 4 * k) < le<i32>(f, 0x40)) continue;
            for (int c = 0; c < 12; c += 4) W(v[k], 0xc + c, F(v[k], 0xc + c) + F(t, c));
        }
    }
    for (i64 i = 0; i < le<i32>(f, 0); i++) {
        u8* n = verts + i * 0x54 + 0xc;
        const float x = F(n, 0), y = F(n, 4), z = F(n, 8);
        const float len = std::sqrt((x * x + y * y) + z * z);
        if (!(len > kEps)) continue;
        const float k = 1.0f / len;
        W(n, 0, x * k);
        W(n, 4, y * k);
        W(n, 8, z * k);
    }
}
i32 fita_segue_anexos(void* f, void* const* m) noexcept {
    const i32 forca = le<i32>(f, 0x3c);
    i32 solto = 0;  // once set, it applies to the following attachments
    for (i32 i = 0; i < le<i32>(f, 0x270); i++) {
        u8* a = le<u8*>(f, 0x268) + static_cast<i64>(i) * 0x58;
        if (D(a, 0x44) == 0) continue;
        float peso = F(f, 0x38);
        if (forca != 0 || !(1.0f >= F(a, 0x40))) {
            peso = 1.0f;
            solto = 1;
        }
        // T = current * inverse(previous)
        const float ax = -F(a, 0), ay = -F(a, 4), az = -F(a, 8), aw = F(a, 0xc);
        const float inv = 1.0f / F(a, 0x1c);
        const float q[4] = {ax, ay, az, aw};
        const float p[3] = {-F(a, 0x10), -F(a, 0x14), -F(a, 0x18)};
        float r[3], e[3];
        quat_rotaciona_vec3(q, r, p);
        const float esc = F(a, 0x3c);
        for (int k = 0; k < 3; k++) e[k] = (inv * r[k]) * esc;
        quat_rotaciona_vec3(reinterpret_cast<const float*>(a + 0x20), r, e);
        const float bx = F(a, 0x20), by = F(a, 0x24), bz = F(a, 0x28), bw = F(a, 0x2c);
        float t[8];
        t[0] = ((az * by - ay * bz) + aw * bx) + ax * bw;
        t[1] = ((ax * bz - az * bx) + aw * by) + ay * bw;
        t[2] = ((ay * bx - ax * by) + aw * bz) + az * bw;
        t[3] = ((aw * bw - ax * bx) - ay * by) - az * bz;
        for (int k = 0; k < 3; k++) t[4 + k] = r[k] + F(a, 0x30 + 4 * k);
        t[7] = inv * esc;
        if (D(a, 0x54) != 0) {
            if (solto) fita_emite_vertices(a, *m, t, peso);
            else fita_move_vertices(a, *m, t, peso);
        } else {
            if (solto) fita_move_vertices_zera(a, *m, t, peso, i);
            else fita_move_vertices_anexo(a, *m, t, peso, i);
        }
        for (int k = 0; k < 0x20; k += 4) gr<u32>(a, k, D(a, 0x20 + k));
    }
    return solto;
}

// ---- color maps / tables ----
void* imagem_dupla_inicia(void* p) noexcept {
    for (int k = 0; k < 0x210; k += 4) {
        gr<u32>(p, k, kPreto);
        gr<u32>(p, 0x210 + k, 0);
        gr<u32>(p, 0x420 + k, kPreto);
        gr<u32>(p, 0x630 + k, 0);
    }
    return p;
}
void tabela_grade_inicia(void* t) noexcept {
    for (int k = 0; k < 156; k++) gr<u32>(t, 0x80 + 4 * k, kGrade[k]);
}
u32 tabela_grade_le(const void* t, i32 k) noexcept {
    return static_cast<u32>(k) > 0x9b ? 0xffffu : D(t, 0x80 + 4 * static_cast<i64>(k));
}
i32 tabela_grade_posicao(const void* t, i32 k, u32* cl) noexcept {
    const u32 v = tabela_grade_le(t, k);
    if (v == 0xffff) return 0;
    cl[0] = v & 0xff;
    cl[1] = v >> 8 & 0xff;
    return 1;
}
void tabela_tecla_inicia(void* t) noexcept {
    for (int k = 0; k < 156; k++) gr<u32>(t, 0x30 + 4 * k, kTecla[k]);
}
i32 tabela_tecla_le(const void* t, i32 k, u32* v) noexcept {
    *v = static_cast<u32>(k) > 0x9b ? 0u : D(t, 0x30 + 4 * static_cast<i64>(k));
    return *v != 0;
}
void imagem_onda_horizontal(u8* img, float t, const void* cor) noexcept {
    const Janela j(t);
    for (u32 i = 0; i < 22; i++) {
        if (!j.dentro(static_cast<float>(i) * f_1_21())) continue;
        for (int l = 0; l < 6; l++) {
            soma_rgb(img + 4 * i + 0x58 * l, cor);
            gr<u32>(img, 0x210 + 4 * i + 0x58 * l, 1);
        }
    }
}
void imagem_onda_mapa(const void* s, u8* img, float t, const void* cor) noexcept {
    const Janela j(t);
    const u8* const cab = desl(s, 0x10);
    for (i32 i = 0; i < 0x94; i++) {
        const bool ult = i == 0x93;
        const i32 chave = ult ? 0x9a : i + 1;
        const u8* achado = cab;  // lower_bound
        for (const u8* no = le<const u8*>(cab); no != nullptr;) {
            if (le<i32>(no, 0x18) >= chave) {
                achado = no;
                no = le<const u8*>(no, 8);
            } else {
                no = le<const u8*>(no, 0x10);
            }
        }
        const float v = achado != cab && !(chave < le<i32>(achado, 0x18)) ? F(achado, 0x1c) : 0.0f;
        if (!j.dentro(v)) continue;
        soma_rgb(img + (ult ? 0x268 : 4 * i + 4), cor);
        gr<u32>(img, ult ? 0x4d4 : 4 * i + 0x270, 1);
    }
}
i32 evento_indice(i32 codigo) noexcept {
    for (i32 i = 0; i < 135; i++)
        if (kEventos[i] == codigo) return i;
    return -1;
}
void pano_descreve_buffers(void* out, const void* p, const void* def) noexcept {
    gr<u32>(out, 0, D(p, 0x14));
    gr<u32>(out, 4, D(p, 0xc));
    gr<u32>(out, 8, D(p, 0x4ca4));
    gr<u32>(out, 0xc, D(p, 0x4cac));
    gr<u32>(out, 0x10, D(def, 0xc) >> 2 & 1);
    gr<u32>(out, 0x14, D(p, 0x5c48));
    gr<const void*>(out, 0x18, desl(def, 0x58));
    gr<const void*>(out, 0x20, desl(def, 0xb8));
    gr<const void*>(out, 0x28, desl(p, 0xc7c));
    gr<const void*>(out, 0x30, desl(p, 0x7c));
}

// ---- defaults ----
void padrao_ambient_sound_group(void* d) noexcept {
    std::memset(d, 0, 0x9c);
    gr<u64>(d, 0x10, ~0ull);
    for (i64 o : {0x20, 0x34}) {
        gr<u32>(d, o, 0xb4);
        gr<u32>(d, o + 4, 0x78);
        gr<u32>(d, o + 8, ~0u);
    }
    gr<u32>(d, 0x44, 0x12c);
}
void padrao_explosion_group(void* d) noexcept {
    std::memset(d, 0, 0x40);
    W(d, 0x2c, 1.0f);
    W(d, 0x38, 100.0f);
}
void padrao_cloth_group(void* d) noexcept {
    std::memset(d, 0, 0x64);
    gr<u32>(d, 0x10, 0x19);
    W(d, 0x14, 0.5f);
    W(d, 0x18, 1.0f);
    W(d, 0x1c, 1.0f);
    W(d, 0x20, 0.5f);
    W(d, 0x24, 0.1f);
    W(d, 0x28, 1.0f);
    W(d, 0x2c, 1.0f);
    W(d, 0x34, 1.5f);
    W(d, 0x38, 0.1f);
    W(d, 0x3c, 0.1f);
    gr<u32>(d, 0x50, ~0u);
}
void padrao_animation2d_group(void* d) noexcept {
    std::memset(d, 0, 0x40);
    gr<u32>(d, 0x10, 2);
    gr<u32>(d, 0x14, 2);
    gr<u32>(d, 0x28, ~0u);
}

// ---- keys / hash table ----
bool id96_igual(const void* a, const void* b) noexcept { return std::memcmp(a, b, 12) == 0; }
bool id128_igual(const void* a, const void* b) noexcept { return std::memcmp(a, b, 16) == 0; }
bool texto_rep_igual(const void* a, const void* b) noexcept {
    const void *ra = le<const void*>(a), *rb = le<const void*>(b);
    if (ra == rb) return true;
    if (le<u64>(ra, 8) != le<u64>(rb, 8)) return false;
    return std::strcmp(le<const char*>(a, 8), le<const char*>(b, 8)) == 0;
}
bool chave_variante_igual(const void* a, const void* b) noexcept {
    const u32 tipo = D(a, 8);
    if (tipo != D(b, 8)) return false;
    if (tipo == 2) return id96_igual(desl(a, 0xc), desl(b, 0xc));
    if (tipo != 1 || id128_igual(desl(a, 0x18), desl(b, 0x18))) return true;
    return le<u64>(le<const void*>(a, 0x28), 8) != 0 && texto_rep_igual(desl(a, 0x28), desl(b, 0x28));
}
void* hash_procura_de_20(void* out, void* it, const void* fim, const void* chave) noexcept {
    return hash_procura<0x20>(out, it, fim, chave);
}
void* hash_procura_de_08(void* out, void* it, const void* fim, const void* chave) noexcept {
    return hash_procura<8>(out, it, fim, chave);
}
bool mapa_u64_contem(const void* m, u64 chave) noexcept {
    const void* const* baldes = le<const void* const*>(m, 0x10);
    if (baldes == nullptr) return false;
    for (const void* n = baldes[fmix64(chave) & (le<u64>(m, 8) - 1)]; n != nullptr; n = le<const void*>(n))
        if (le<u64>(n, 8) == chave) return true;
    return false;
}
bool evento_rolagem_aceito(i32 ev) noexcept { return ev == 0x34 || ev == 2 || ev == 0x25 || ev == 1; }

}  // namespace d3priv
