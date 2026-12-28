// PURE-CORE batch 3: see include/d3priv/cor_a.hpp. Compile with -ffp-contract=off.
// The order of the float operations and the read/write order follow the assembly.
#include "d3priv/cor_a.hpp"

#include "core_apoio.hpp"
#include "d3priv/anim_a.hpp"  // round_f32_i32 (1c4820)
#include "d3priv/mov_a.hpp"   // quat_mul (3aa220), quat_rotaciona_vec3 (18c7b0)
#include "d3priv/mov_b.hpp"   // transform_para_mat4 (eaca30)
#include "d3priv/pano_a.hpp"  // curva_min_max (57f3e0)
#include "d3priv/rnd_b.hpp"   // medidor_visivel (586bf0)
#include "d3priv/util_a.hpp"  // cor_hsv_para_rgb (51ce40), curva_amostra_aleatoria (57dad0)

#include <cmath>

namespace d3priv {
using namespace core;
namespace {

constexpr float kEps = 1e-6f, kPi = 3.14159274f, k2Pi = 6.28318548f, k16Pi = 50.2654839f;

const float* fp(const void* p, i64 o) noexcept { return reinterpret_cast<const float*>(desl(p, o)); }
float* fp(void* p, i64 o) noexcept { return reinterpret_cast<float*>(desl(p, o)); }

float curva_max(const void* c) noexcept {
    float mn, mx;
    curva_min_max(c, &mn, &mx);
    return mx;
}

// Maps a to [0, 2pi]; first limits to +-16pi (NaN becomes -16pi).
float volta_positiva(float a) noexcept {
    a = a >= -k16Pi ? mins(a, k16Pi) : -k16Pi;
    while (a < 0.0f) a += k2Pi;
    while (a > k2Pi) a -= k2Pi;
    return a;
}

// Common step of 589b10/589d20: d = signed distance, |d| >= eps. Returns false if the
// step reaches the target; otherwise *passo.
bool passo_com_freada(float v, float d, float vmax, float acel, float limiar, float* passo) noexcept {
    if (v > 0.0f) {
        if (d < 0.0f) v = 0.0f;
    } else if (!(v >= 0.0f)) {
        if (d > 0.0f) v = 0.0f;
    }
    const float s = d >= 0.0f ? 1.0f : -1.0f;
    const float freada = (v * v) / std::fabs(d + d);
    if (std::fabs(freada) > limiar) v = v - freada * s;
    else if (!(std::fabs(v) > vmax)) v = s * acel + v;
    if (!(std::fabs(d) > std::fabs(v))) return false;
    *passo = v >= -vmax ? mins(v, vmax) : -vmax;
    return true;
}

// Index of the first group (0x24 bytes, key at +0x20) with the key, starting at i.
u32 acha_grupo(const void* def, i32 id, u32 i = 0) noexcept {
    const u32 n = D(def, 0x14);
    const u8* g = le<const u8*>(def, 0x20);
    while (i < n && le<i32>(g, static_cast<i64>(i) * 0x24 + 0x20) != id) i++;
    return i;
}

}  // namespace

// ---- color / image / curve ----
void extensao_acumula(void* c, const void* filho) noexcept {
    const bool vert = D(c, 0xa60) != 0;
    const float v = F(filho, vert ? 0x504 : 0x508);
    const float d = F(filho, vert ? 0x500 : 0x4fc) - F(c, vert ? 0xa74 : 0xa70);
    W(c, 0xa80, std::fabs(d) >= kEps ? maxs(v, F(c, 0xa80)) : v);
}
u8* seletor_cor_rgb(const void* o, u8* out) noexcept {
    cor_hsv_para_rgb(out, le<double>(o, 0xc70), le<double>(o, 0xc78), le<double>(o, 0xc80));
    return out;
}
void imagem_copia_com_passo(u32* dst, u32 larg, u32 alt, u32 passo, const u32* src) noexcept {
    if (passo == larg) {
        std::memcpy(dst, src, static_cast<std::size_t>(alt * larg) * 4);
        return;
    }
    const u32 salto = passo - larg;
    for (u32 y = 0; y < alt; y++, dst += salto)
        for (u32 x = 0; x < larg; x++) *dst++ = *src++;
}
void curva_amostra_vec3(const void* c, u32* rng, float* out) noexcept {
    const float z = curva_amostra_aleatoria(c, rng);
    const float y = curva_amostra_aleatoria(c, rng);
    const float x = curva_amostra_aleatoria(c, rng);
    out[1] = y;
    out[2] = z;
    out[0] = x;
}
float particula_vida_maxima(const void* p) noexcept {
    const float a = curva_max(desl(p, 0x30)), b = curva_max(desl(p, 0xf0)), c = curva_max(desl(p, 0x4e8));
    return maxs(c, b) * a;
}
float particula_duracao(const void* p) noexcept {
    const u32 t = D(p, 0xc);
    if (t == 1 || t == 3 || t == 4) return F(p, 0x8dc);
    float base;
    switch (D(p, 0x3d0)) {
        case 1: base = 1.0f; break;
        case 4: case 10: base = curva_max(desl(p, 0x340)); break;
        case 5: case 9: {
            const float a = curva_max(desl(p, 0x340));
            base = maxs(curva_max(desl(p, 0x370)), a);
            break;
        }
        default: return F(p, 0x8dc);
    }
    return mins(F(p, 0x8dc), base + particula_vida_maxima(p));
}
void particula_ajusta_duracao(void* p) noexcept {
    if (!(D(p, 8) & 0x20)) W(p, 0x8dc, particula_duracao(p));
}

// ---- names / text ----
const char* denuncia_nome(i32 motivo) noexcept {
    static const char* const nomes[] = {
        "spam", "harassment", "real_life_threat", "inappropriate_name", "inappropriate_battletag",
        "hacks", "bot", "inappropriate_post", "inappropriate_clan_name", "inappropriate_community_name",
        "inappropriate_clan_desc", "inappropriate_community_desc"};
    return static_cast<u32>(motivo) > 11 ? "other" : nomes[motivo];
}
const char* camera_hardpoint(i32 tipo, float dist) noexcept {
    if (tipo == 0) return "HP_Camera";
    if (tipo != 1) return "";
    const u32 lim = 0x3fabf259u;  // 1.34333
    return dist > le<float>(&lim) ? "HP_Camera1" : "HP_Camera2";
}
u32 texto_para_u32(const char* s) noexcept {
    if (s == nullptr) return 0;
    u32 v = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        for (s += 2; *s; s++) {
            const char c = *s;
            u32 d;
            if (c >= '0' && c <= '9') d = static_cast<u32>(c - '0');
            else if (c >= 'A' && c <= 'F') d = static_cast<u32>(c - 'A' + 10);
            else if (c >= 'a' && c <= 'f') d = static_cast<u32>(c - 'a' + 10);
            else break;
            v = (v << 4) + d;
        }
        return v;
    }
    for (; *s >= '0' && *s <= '9'; s++) v = v * 10 + static_cast<u32>(*s - '0');
    return v;
}

// ---- animated mesh ----
void* camera_evento_inicia(void* o, const void* dono) noexcept {
    gr<u64>(o, 0, 0x141064e20ull);  // exe vtables
    gr<u64>(o, 8, 0x141064eb0ull);
    gr<const void*>(o, 0x10, dono);
    gr<u8>(o, 0x18, 0);
    return o;
}
float grupo_fracao(const void* a, const void* def, i32 id) noexcept {
    const u32 i = acha_grupo(def, id);
    if (i >= D(def, 0x14)) return 1.0f;
    const u8* m = le<const u8*>(a, 8) + static_cast<i64>(i) * 0x80;
    return F(m, 0x20) / F(m, 0x24);
}
void medidor_reinicia(void* m) noexcept {
    gr<u32>(m, 0x54, 1);
    gr<u32>(m, 0, 0);
    gr<u32>(m, 0x38, 0);
}
void grupo_reinicia(void* a, const void* def, i32 id) noexcept {
    for (u32 i = acha_grupo(def, id); i < D(def, 0x14); i = acha_grupo(def, id, i + 1))
        medidor_reinicia(le<u8*>(a, 8) + static_cast<i64>(i) * 0x80);
}
u32 grupo_valor(const void* a, const void* def, i32 id) noexcept {
    const u32 i = acha_grupo(def, id);
    return i < D(def, 0x14) ? D(le<const u8*>(a, 8), static_cast<i64>(i) * 0x80) : 0;
}
u32 grupo_quadro(const void* a, const void* def, i32 id) noexcept {
    const u32 i = acha_grupo(def, id);
    return i < D(def, 0x14) ? D(le<const u8*>(a, 8), static_cast<i64>(i) * 0x80 + 4) : ~0u;
}
i32 faixa_ativa(const void* a, const void* def, i32 id) noexcept {
    if (id == 0) return 0;
    for (i64 i = 0; i < static_cast<i64>(D(def, 0x28)); i++)
        if (le<i32>(le<const u8*>(def, 0x38), i * 0x12c + 0x128) == id &&
            D(le<const u8*>(a, 0x18), i * 0x1c + 0x10) != 0)
            return 1;
    return 0;
}
i32 grupo_ativo(const void* a, const void* def, i32 id) noexcept {
    for (u32 i = acha_grupo(def, id); i < D(def, 0x14); i = acha_grupo(def, id, i + 1))
        if (D(le<const u8*>(a, 0x28), static_cast<i64>(i) * 0x28) != 0) return 1;
    return 0;
}
void faixa_inicia(void* m, const void* faixa) noexcept {
    gr<u32>(m, 0, D(faixa, 0));
    W(m, 4, F(faixa, 4) + F(faixa, 0));
    gr<u32>(m, 8, D(faixa, 0x10));
    gr<u64>(m, 0xc, 0);
}
void faixa_dispara(void* a, const void* def, i32 id) noexcept {
    if (id == 0) return;
    for (i64 i = 0; i < static_cast<i64>(D(def, 0x28)); i++) {
        const u8* e = le<const u8*>(def, 0x38) + i * 0x12c;
        if (le<i32>(e, 0x128) != id) continue;
        u8* m = le<u8*>(a, 0x18) + i * 0x1c;
        if (medidor_visivel(m, e + 0x10c)) faixa_inicia(m, e + 0x10c);
    }
}
void quadro_avanca(void* q) noexcept {
    const i32 k = le<i32>(q, 0x50);
    bool zera = k == -1;
    if (D(q, 0x58) != 0) {
        gr<i32>(q, 0x54, k);
        const i32 p = static_cast<i32>(static_cast<u32>(k) + 1u);
        gr<i32>(q, 0x50, p);
        zera = p >= le<i32>(q, 0);
    }
    if (zera) gr<u32>(q, 0x50, 0);
    gr<u32>(q, 0x58, 0);
}
void canal_padrao(void* c, u32 id, u32 modo) noexcept {
    W(c, 0xc, 1.0f);
    gr<u32>(c, 0x20, 0);
    gr<u32>(c, 0x28, 0);
    gr<u64>(c, 0x30, 0);
    gr<u64>(c, 0x4c, 0);
    gr<u64>(c, 0x60, 0);
    gr<u64>(c, 0x78, 0);
    W(c, 0x10, 1.0f);
    gr<u32>(c, 0x14, 0);
    gr<u64>(c, 4, ~0ull);
    W(c, 0x1c, -1.0f);
    gr<u32>(c, 0x2c, id);
    gr<u32>(c, 0x68, modo);
    gr<u64>(c, 0x6c, ~0ull);
}
void canal_inicia(void* c, u32 id, float vel, u32 modo) noexcept {
    std::memset(c, 0, 0x80);
    W(c, 0x58, vel);
    canal_padrao(c, id, modo);
}
void colisao_atualiza(void* inst, float* mats, float* mn, float* mx, const void* def, i32 n) noexcept {
    const float inf = 3.40282347e+38f;
    float lo[3] = {inf, inf, inf}, hi[3] = {-inf, -inf, -inf};
    for (i64 i = 0; i < n; i++) {
        float* e = fp(inst, i * 0x60);
        const u8* d = desl(def, i * 0x138);
        const float s = e[7];
        float v[3], r[3], q[4];
        for (int k = 0; k < 3; k++) v[k] = s * F(d, 0x9c + 4 * k);
        quat_rotaciona_vec3(e, r, v);
        const float px = e[4], py = e[5], pz = e[6];
        quat_mul(e, q, fp(d, 0x8c));
        std::memcpy(e + 8, q, 16);
        e[12] = r[0] + px;
        e[13] = r[1] + py;
        e[14] = r[2] + pz;
        e[15] = s * F(d, 0xa8);
        for (int k = 0; k < 3; k++) v[k] = s * F(d, 0xfc + 4 * k);
        quat_rotaciona_vec3(e, r, v);
        quat_mul(e, q, fp(d, 0xec));
        std::memcpy(e + 16, q, 16);
        e[20] = r[0] + px;
        e[21] = r[1] + py;
        e[22] = r[2] + pz;
        e[23] = s * F(d, 0x108);
        transform_para_mat4(e + 16, mats + 16 * i);
        const float s2 = e[7], raio = s2 * F(d, 0x68);
        for (int k = 0; k < 3; k++) v[k] = s2 * F(d, 0x5c + 4 * k);
        quat_rotaciona_vec3(e, r, v);
        for (int k = 0; k < 3; k++) {
            const float c = r[k] + e[4 + k];
            lo[k] = mins(c - raio, lo[k]);
            hi[k] = maxs(c + raio, hi[k]);
        }
    }
    for (int k = 0; k < 3; k++) mn[k] = lo[k];
    for (int k = 0; k < 3; k++) mx[k] = hi[k];
}
i32 canal_em_movimento(const void* c) noexcept {
    if (std::fabs(F(c, 0x28)) >= kEps && D(c, 0x40) == 0) return 1;
    return D(c, 0x4c) != 0;
}

// ---- movement ----
void gira_ate_angulo(float vel, float ang, float vmax, float acel, float limiar, float alvo,
                     float* out) noexcept {
    float d = volta_positiva(alvo - ang);
    if (d > kPi) d -= k2Pi;
    float passo;
    if (!(std::fabs(d) >= kEps)) *out = ang;
    else if (!passo_com_freada(vel, d, vmax, acel, limiar, &passo)) *out = alvo;
    else *out = volta_positiva(passo + ang);
}
void move_ate_valor(float vel, float pos, float vmax, float acel, float limiar, float alvo,
                    float* out) noexcept {
    const float d = alvo - pos;
    if (!(std::fabs(d) >= kEps)) return;
    float passo;
    *out = passo_com_freada(vel, d, vmax, acel, limiar, &passo) ? passo + pos : alvo;
}

// ---- memory / sound ----
void* pool_embutido_inicia(void* p) noexcept {
    gr<u64>(p, 0, 0);
    gr<u64>(p, 8, 0);
    gr<u32>(p, 0x10, 0);
    u8* b = desl(p, 0x20);
    gr<void*>(b, 0, b + 0x40);
    gr<u64>(b, 8, 0);
    gr<u32>(b, 0x10, 0x200);
    gr<u64>(b, 0x14, 0x18);
    gr<u32>(b, 0x1c, 0);
    gr<u32>(b, 0x24, 0x200);
    gr<u64>(b, 0x28, 0);
    gr<void*>(b, 0x30, b + 0x3040);
    gr<u32>(b, 0x38, 0x40);
    std::memset(b + 0x3040, 0xff, 0x40);
    gr<u32>(b, 0x3c, 0x600df00d);
    gr<void*>(p, 0x18, b);
    return p;
}
i32 som_canais_do_tipo(i32 tipo) noexcept { return tipo >= 1 && tipo <= 6 ? tipo + 1 : 0; }
void lista_move_para_fim(void* lista, void* const* no) noexcept {
    void* n = *no;  // node: +8 previous, +0x10 next; list: +0 start, +8 end
    void* prox = le<void*>(n, 0x10);
    if (prox == nullptr) return;
    void* ant = le<void*>(n, 8);
    if (ant != nullptr) gr<void*>(ant, 0x10, prox);
    else gr<void*>(lista, 0, prox);
    gr<void*>(prox, 8, ant);
    void* fim = le<void*>(lista, 8);
    gr<void*>(fim, 0x10, n);
    gr<void*>(n, 8, fim);
    gr<void*>(n, 0x10, nullptr);
    gr<void*>(lista, 8, n);
}
i32 som_formato_por_bits(i32 bits) noexcept { return bits == 8 ? 1 : bits == 0x10 ? 2 : bits == 0x18 ? 3 : 0; }
void reverb_para_interno(void* out, const void* p, const void* extra) noexcept {
    std::memset(out, 0, 0x30);
    if (extra != nullptr) {
        static constexpr u8 de[] = {0x18, 0x28, 0x30, 0x48, 0x1c};
        for (int k = 0; k < 5; k++) gr<u32>(out, 4 * k, D(p, de[k]));
        gr<u32>(out, 0x1c, D(p, 0x4c));
        W(out, 0x20, static_cast<float>(le<i32>(p, 0x14)));
        gr<u32>(out, 0x14, D(extra, 0xc));
        gr<u32>(out, 0x18, D(extra, 0x10));
        for (int k = 0; k < 12; k += 4) gr<u32>(out, 0x24 + k, D(extra, k));
        return;
    }
    W(out, 0, F(p, 0x18) * 1000.0f);
    W(out, 4, F(p, 0x28) * 1000.0f);
    W(out, 8, F(p, 0x30) * 1000.0f);
    gr<u32>(out, 0xc, D(p, 0x48));
    const float dif = F(p, 0x1c) * 100.0f;
    W(out, 0x10, dif >= 0.0f ? mins(dif, 100.0f) : 0.0f);
    W(out, 0x14, 100.0f);
    W(out, 0x18, 100.0f);
    gr<u32>(out, 0x1c, D(p, 0x4c));
    const float ganho = static_cast<float>(le<i32>(p, 0x14)) * 0.01f;
    W(out, 0x20, ganho >= -48.0f ? mins(ganho, 12.0f) : -48.0f);
    const float hf = static_cast<float>(le<i32>(p, 0x10));
    float corte = 20000.0f;
    if (!(hf >= 0.0f)) {
        const float g = std::pow(10.0f, hf * 0.0005f);
        const float c = F(p, 0x48) / std::sqrt((1.0f - g) / g);
        corte = c >= 20.0f ? mins(c, 20000.0f) : 20.0f;
    }
    W(out, 0x24, corte);
    const i32 cedo = le<i32>(p, 0x24), tarde = le<i32>(p, 0x2c);
    float mistura = 100.0f;
    if (cedo > -10000) {
        const float g = std::pow(10.0f, static_cast<float>(static_cast<i32>(static_cast<u32>(tarde) -
                                                                            static_cast<u32>(cedo))) * 0.0005f);
        mistura = (100.0f / (g + 1.0f)) * g;
    }
    W(out, 0x28, mistura);
    const float a = std::pow(10.0f, static_cast<float>(tarde) * 0.001f);
    const float b = std::pow(10.0f, static_cast<float>(cedo) * 0.001f);
    const float nivel = std::log10(a + b) * 10.0f + static_cast<float>(le<i32>(p, 0xc)) * 0.01f;
    W(out, 0x2c, nivel >= -80.0f ? mins(nivel, 20.0f) : -80.0f);
}
void reverb_de_interno(void* out, const void* in, void* extra) noexcept {
    std::memset(out, 0, 0x58);
    gr<u32>(out, 0x18, D(in, 0));
    gr<u32>(out, 0x28, D(in, 4));
    gr<u32>(out, 0x30, D(in, 8));
    gr<u32>(out, 0x48, D(in, 0xc));
    gr<u32>(out, 0x1c, D(in, 0x10));
    gr<u32>(out, 0x4c, D(in, 0x1c));
    gr<i32>(out, 0x14, round_f32_i32(F(in, 0x20)));
    if (extra == nullptr) return;
    gr<u32>(extra, 0xc, D(in, 0x14));
    gr<u32>(extra, 0x10, D(in, 0x18));
    for (int k = 0; k < 12; k += 4) gr<u32>(extra, k, D(in, 0x24 + k));
}
void ondula_malha(const void* c, const float* dir, float amp, float fase, float dt) noexcept {
    const void* cfg = le<const void*>(c, 0x328);
    const float freq = F(cfg, 0x320);
    const float kv = (freq * F(cfg, 0x324)) * -12.5663706f;  // -4 pi f z
    const float kx = (freq * freq) * 39.4784203f;            // (2 pi f)^2
    const float base = F(cfg, 0x330), osc = F(cfg, 0x32c), lim_cfg = F(cfg, 0x328);
    const bool calcula = !difere(0.0f, F(c, 0x270));
    const i64 n = le<i32>(c, 0x178);
    void* const* nos = le<void* const*>(c, 0x170);
    for (i64 i = 0; i < n; i++) {
        void* o = nos[i];
        if (calcula) {
            const float f = base - (std::cos(F(o, 0x1d4) * k2Pi + fase) * amp) * osc;
            const float k = 0.0166666675f;  // 1/60
            W(o, 0x29c, (f * dir[1]) * k);
            W(o, 0x298, (f * dir[0]) * k);
        }
        const float vx = (((F(o, 0x290) * kv - kx * F(o, 0x288)) * dt) + F(o, 0x298)) + F(o, 0x290);
        const float vy = (((F(o, 0x294) * kv - kx * F(o, 0x28c)) * dt) + F(o, 0x29c)) + F(o, 0x294);
        float x = vx * dt + F(o, 0x288), y = vy * dt + F(o, 0x28c);
        W(o, 0x290, vx);
        W(o, 0x294, vy);
        W(o, 0x288, x);
        W(o, 0x28c, y);
        float lim = F(o, 0x1e4) * lim_cfg;
        const float d2 = y * y + x * x;
        if (!(d2 > lim * lim)) continue;
        const float d = std::sqrt(d2);
        if (d > kEps) {
            const float inv = 1.0f / d;
            y *= inv;
            x *= inv;
        }
        lim *= 0.95f;
        W(o, 0x288, x * lim);
        W(o, 0x28c, lim * y);
        gr<u64>(o, 0x290, 0);
    }
}
u32 som_posicao_total(const void* s, u32 resta) noexcept {
    const u32 tam = D(s, 0x94), ini = D(s, 0x9c), fim = D(s, 0xa0);
    u32 r = tam - resta;
    if ((ini != 0 || fim != 0) && tam > fim) r += (fim - ini) * D(s, 0x98);
    return r;
}
u32 som_quadros_para_tempo(const void* s, u32 q) noexcept {
    const u32 k = D(s, 0xb0);
    return k == 0 ? 0 : k * q / 60 + D(s, 0xac);
}
void padrao_music_group(void* d) noexcept {
    std::memset(d, 0, 0x50);
    gr<u32>(d, 0xc, 1);
    W(d, 0x10, -3.0f);
    for (i64 o : {0x30, 0x40}) {
        gr<u32>(d, o, ~0u);
        gr<u32>(d, o + 4, 0xb4);
        gr<u32>(d, o + 8, 0x78);
    }
}
void padrao_reverb_group(void* d) noexcept {
    static constexpr u32 v[] = {
        0x11, 0x418ddbf5, 0x3f800000, 0xfffffd7f, 0xffffff9c, 0, 0x3fbeb852, 0x3f547ae1, 0x3f800000,
        0xfffff5d6, 0x3c343958, 0xfffff5a8, 0x3c343958, 0x3e800000, 0, 0x3e800000, 0, 0xc1b9ea4b,
        0x459c4000, 0x437a0000, 0x405cd845};
    std::memset(d, 0, 0x68);
    std::memcpy(desl(d, 0xc), v, sizeof v);
}

}  // namespace d3priv
