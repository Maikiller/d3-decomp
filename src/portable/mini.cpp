// Frente mini (0x140360000-0x14036ffff, minimapa). Endereços sem o prefixo 0x140.
#include "d3priv/mini.hpp"

#include <cstring>

#include "d3priv/rnd_b.hpp"  // mundo_para_celula (362a30)

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

template <class T>
T le(const void* p, std::size_t off) noexcept {
    T v;
    std::memcpy(&v, static_cast<const u8*>(p) + off, sizeof v);
    return v;
}
template <class T>
void gr(void* p, std::size_t off, T v) noexcept {
    std::memcpy(static_cast<u8*>(p) + off, &v, sizeof v);
}

// 0x14073cdf0
bool tipo_excluido(u32 t) noexcept {
    if (t == 2 || t == 0x4b) return true;
    const u32 k = t - 0xb;
    return k <= 0x3b && ((0x0c80000000400001ull >> k) & 1);
}

// cabeçalho de bloco usado pelo construtor 363860
void bloco(u8* b, u32 tam) noexcept {
    gr<u32>(b, 4, 0xa);
    gr<u32>(b, 0, tam);
    gr<u32>(b, 8, 0);
    gr<u64>(b, 0x10, 0);
    gr<u32>(b, 0x18, 0x20200);
    gr<u64>(b, 0x20, 0);
    gr<u32>(b, 0x28, 0x600df00d);
}

// contêiner com bloco embutido em +0x20
void conteiner(u8* c, u32 tam) noexcept {
    gr<u64>(c, 0, 0);
    gr<u64>(c, 8, 0);
    gr<u32>(c, 0x10, 0);
    gr<u64>(c, 0x18, 0);
    bloco(c + 0x20, tam);
    gr<u8*>(c, 0x18, c + 0x20);
    gr<u32>(c, 0x50, 1);
}

}  // namespace

float grade_fracao_ff(const void* g) noexcept {
    const i32 linhas = le<i32>(g, 0x34);
    const i32 passo = le<i32>(g, 0x30);
    const u8* cel = le<const u8*>(g, 0x28);
    u32 n = 0;
    for (i32 y = 0; y < linhas; y++, cel += passo)
        for (i32 x = 0; x < passo; x++)
            if (cel[x] == 0xff) n++;
    return static_cast<float>(static_cast<i32>(n)) /
           (static_cast<float>(linhas) * static_cast<float>(passo));
}

std::int32_t grade_celula_marcada(const float* pos, const void* g) noexcept {
    if (!g) return 0;
    const u8* cel = le<const u8*>(g, 0x28);
    if (!cel) return 1;
    i32 c[2];
    mundo_para_celula(g, pos, c);
    const i32 passo = le<i32>(g, 0x30);
    if (c[0] < 0 || c[0] >= passo) return 0;
    if (c[1] < 0 || c[1] >= le<i32>(g, 0x34)) return 0;
    // imul/add de 32 bits (com wrap) e movsxd
    const i32 i = static_cast<i32>(static_cast<u32>(passo) * static_cast<u32>(c[1]) +
                                   static_cast<u32>(c[0]));
    return cel[i] != 0;
}

void mapa_zera_c90(void* m) noexcept {
    gr<u64>(m, 0xc90, 0);
    gr<u64>(m, 0xc98, 0);
}

void mapa_reinicia_cac(void* m) noexcept { gr<u32>(m, 0xcac, 0x3f800000); }

std::int32_t mapa_objeto_aceito(const void* obj, const void* def) noexcept {
    if (!(le<u8>(def, 0x244) & 4) && !(le<u8>(obj, 0x1d8) & 2)) return 0;
    const u32 t = le<u32>(obj, 0x1b8);
    if (t != ~0u && tipo_excluido(t)) return 0;
    return 1;
}

void* mapa_estado_constroi(void* o) noexcept {
    u8* p = static_cast<u8*>(o);
    gr<u32>(p, 0, ~0u);
    gr<u32>(p, 4, 3);
    gr<u64>(p, 8, ~0ull);
    gr<u64>(p, 0x10, ~0ull);
    conteiner(p + 0x20, 0x38);
    u8* c = p + 0x78;
    conteiner(c + 0x10, 0x50);
    gr<u64>(c, 8, 0);
    gr<u32>(c, 0, 1);
    bloco(p + 0xe0, 0x180);
    conteiner(p + 0x110, 0x18);
    return o;
}

void* lista_busca_por_id(const void* c, std::uint32_t id) noexcept {
    for (u8* n = le<u8*>(c, 0x10); n; n = le<u8*>(n, 0x48))
        if (le<u32>(n, 8) == id) return n;
    return nullptr;
}

void marcador_modo1(void* o, std::uint32_t a, std::uint32_t b) noexcept {
    gr<u32>(o, 0x3c, 1);
    gr<u32>(o, 0x60, a);
    gr<u32>(o, 0x64, b);
}

void marcador_modo2(void* o, std::uint32_t a) noexcept {
    gr<u32>(o, 0x3c, 2);
    gr<u32>(o, 0x64, a);
}

std::int32_t lista_tem_item_valido(const void* c) noexcept {
    for (const u8* n = le<const u8*>(c, 0x10); n;) {
        const u8* grupo = le<const u8*>(n, 0x10);
        n = le<const u8*>(n, 0x48);
        while (grupo) {
            const u8* cab = le<const u8*>(grupo, 0x160);
            grupo = le<const u8*>(grupo, 0x178);
            for (const u8* it = le<const u8*>(cab, 0); it; it = le<const u8*>(it, 0x688))
                if (le<u32>(it, 0x30) != ~0u) return 1;
        }
    }
    return 0;
}

}  // namespace d3priv
