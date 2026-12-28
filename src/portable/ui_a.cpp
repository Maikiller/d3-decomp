// PURAS-CORE lote 4: ver include/d3priv/ui_a.hpp.
// A ordem de leitura/escrita segue o assembly.
#include "d3priv/ui_a.hpp"

#include "core_pool.hpp"
#include "d3priv/fita_a.hpp"  // id96_igual (6e81e0)
#include "d3priv/pano_a.hpp"  // conjunto_u64_contem (4f1c50)
#include "d3priv/rnd_b.hpp"   // fnv1a_u32 (175420)
#include "d3priv/txt_a.hpp"   // str_copy_n (10fb00)

namespace d3priv {
using namespace core;
namespace {

void copia_u32(void* d, i64 od, const void* s, i64 os) noexcept { gr<u32>(d, od, D(s, os)); }

void nome_copia(void* d, const void* nome) noexcept {
    nome_define(d, le<u64>(nome), reinterpret_cast<const char*>(desl(nome, 8)));
}
// Lista circular vazia {0, self, self, 0} e a variante com contagem.
void lista4(void* p, i64 o) noexcept {
    u8* q = desl(p, o);
    gr<u64>(q, 0, 0);
    gr<void*>(q, 8, q);
    gr<void*>(q, 0x10, q);
    gr<u64>(q, 0x18, 0);
}
void lista5(void* p, i64 o) noexcept {
    lista4(p, o);
    gr<u64>(p, o + 0x20, 0);
}
void tabela(void* p, i64 o) noexcept {
    gr<u64>(p, o, 8);
    gr<u64>(p, o + 8, 0);
    gr<u64>(p, o + 0x10, 0);
    W(p, o + 0x18, 1.0f);
}
void arvore(void* p, i64 o, u32 cap) noexcept {
    u8* q = desl(p, o);
    gr<u64>(q, 0, 0);
    gr<u64>(q, 8, 0);
    gr<u32>(q, 0x10, 0);
    gr<void*>(q, 0x18, q + 0x20);
    gr<u32>(q, 0x20, cap);
    gr<u32>(q, 0x24, 0xa);
    gr<u32>(q, 0x28, 0);
    gr<u64>(q, 0x30, 0);
    gr<u32>(q, 0x38, 0x20200);
    gr<u64>(q, 0x40, 0);
    gr<u32>(q, 0x48, 0x600df00d);
    gr<u32>(q, 0x50, 1);
}
void marca(void* c, u32 bit) noexcept {
    gr<u32>(c, 0x50, D(c, 0x50) | bit);
    gr<u32>(c, 0x15c, 1);
}
void bit_28(void* c, u32 m, bool liga) noexcept {
    const u32 v = D(c, 0x28), n = liga ? v | m : v & ~m;
    if (n != v) gr<u32>(c, 0x158, 1);
    gr<u32>(c, 0x20, D(c, 0x20) | 1);
    gr<u32>(c, 0x28, n);
}
void bit_dc(void* c, u32 m, bool liga) noexcept {
    const u32 v = D(c, 0xdc), n = liga ? v | m : v & ~m;
    if (n != v) gr<u32>(c, 0x15c, 1);
    gr<u32>(c, 0x50, D(c, 0x50) | 0x8000);
    gr<u32>(c, 0xdc, n);
}
void modo_90(void* c, u32 k) noexcept {
    if (D(c, 0x90) == k) return;
    marca(c, 8);
    gr<u32>(c, 0x90, k);
}
void valor_sempre(void* c, i64 o, u32 v, u32 bit) noexcept {
    const u32 velho = D(c, o);
    gr<u32>(c, o, v);
    gr<u32>(c, 0x15c, velho != v);
    gr<u32>(c, 0x50, D(c, 0x50) | bit);
}

template <class Igual>
void* hash_busca(const void* tab, void* out, u64 h, Igual igual) noexcept {
    const u64 n = le<u64>(tab, 0);
    u8* const baldes = le<u8*>(tab, 8);
    const u64 fim = reinterpret_cast<u64>(baldes) + n * 8;
    u64 balde = fim;
    const void* no = nullptr;
    if (baldes != nullptr) {
        const u64 b = reinterpret_cast<u64>(baldes) + (h & (n - 1)) * 8;
        no = le<const void*>(baldes, static_cast<i64>(h & (n - 1)) * 8);
        while (no != nullptr && !igual(no)) no = le<const void*>(no);
        if (no != nullptr) balde = b;
    }
    gr(out, 0, no);
    gr<u64>(out, 8, balde);
    gr<u64>(out, 0x10, fim);
    return out;
}
i32 posicao(const void* const* v, u64 n, const void* item, const void* oculto, bool tem_oculto) noexcept {
    for (u32 i = 0; i < n; i++)
        if (!(tem_oculto && v[i] == oculto) && v[i] == item) return static_cast<i32>(i);
    return -1;
}

}  // namespace

i32 filtro_evento_aceita(const FiltroEventoUi& f, i32 ev) noexcept {
    return ev == f.tipo || ev == 2 || ev == 0x25 || ev == 1 || (f.aceita3 && ev == 3) || (f.aceita4 && ev == 4);
}

// ---- widgets ----
void widget_copia_margens(void* d, const void* s) noexcept {
    gr<u32>(d, 0xa84, 0);
    for (i64 k = 0; k < 0x1c; k += 4) copia_u32(d, 0xa60 + k, s, 0x9f8 + k);
    copia_u32(d, 0xa7c, d, 0x504);
    copia_u32(d, 0xa80, d, 0x508);
}
void widget_copia_margens_b(void* d, const void* s) noexcept {
    for (i64 k = 0; k < 0x10; k += 4) copia_u32(d, 0xa60 + k, s, 0x9f8 + k);
    copia_u32(d, 0xa70, s, 0xa14);
    copia_u32(d, 0xa74, s, 0xa08);
    copia_u32(d, 0xa78, s, 0xa0c);
    copia_u32(d, 0xa7c, s, 0xa10);
    gr<u32>(d, 0xa80, 0);
}
void* widget_base_inicia(void* p) noexcept {
    gr<u64>(p, 0, 0x14105ed98ull);  // vtable do exe
    gr<u64>(p, 0x20, 0);
    gr<u32>(p, 0x28, 0);
    return p;
}

// ---- chaves ----
u32 fnv1a_id96(const void* p) noexcept {
    u32 h = 0x811c9dc5u;
    for (i64 k = 0; k < 12; k++) h = (h ^ le<u8>(p, k)) * 0x1000193u;
    return h;
}
u32 chave_hash_id96_u32(const void* p) noexcept { return fnv1a_u32(D(p, 0xc)) ^ fnv1a_id96(p); }
u32 chave_hash_0_8(const void* p) noexcept { return fnv1a_u32(D(p, 8)) ^ fnv1a_u32(D(p, 0)); }
u32 chave_hash_0_8_10_14(const void* p) noexcept {
    return fnv1a_u32(D(p, 0x14)) ^ fnv1a_u32(D(p, 0x10)) ^ chave_hash_0_8(p);
}
u32 chave_hash_18_20_24_30(const void* p) noexcept {
    return fnv1a_u32(D(p, 0x30)) ^ fnv1a_u32(D(p, 0x24)) ^ fnv1a_u32(D(p, 0x20)) ^ fnv1a_u32(D(p, 0x18));
}
i32 chave_tem_marca(const void* p) noexcept { return static_cast<i32>(D(p, 0x4c) & 1); }
i32 chave_compara(const void* a, const void* b) noexcept {
    const i32 ma = chave_tem_marca(a), mb = chave_tem_marca(b);
    if (ma != mb) return ma ? -1 : 1;
    const i64 x = le<i64>(a, 8), y = le<i64>(b, 8);
    return x < y ? 1 : x > y ? -1 : 0;
}
bool texto_vista_difere(const void* vista, const char* s) noexcept {
    const u64 n = std::strlen(s);
    return le<u64>(vista, 8) != n || std::memcmp(le<const void*>(vista, 0), s, n) != 0;
}

// ---- objetivos ----
const void* passos_busca(const void* c, const void* id96) noexcept {
    const u8* e = le<const u8*>(c, 0x20);
    for (u64 n = le<u64>(c, 0x28); n != 0; n--, e += 0x18)
        if (id96_igual(e + 4, id96)) return e;
    return nullptr;
}
bool passos_concluidos(const void* c) noexcept {
    if (D(c, 0x18) != 1) return false;
    const u8* e = le<const u8*>(c, 0x20);
    for (u64 n = le<u64>(c, 0x28); n != 0; n--, e += 0x18)
        if (D(e, 0x14) == 0 || le<u8>(e, 0x10) == 0) return false;
    return true;
}
bool passos_nenhum_ativo(const void* c) noexcept {
    const u8* e = le<const u8*>(c, 0x20);
    for (u64 n = le<u64>(c, 0x28); n != 0; n--, e += 0x18)
        if (D(e, 0x14) != 0) return false;
    return true;
}
bool passos_todos_ativos(const void* c) noexcept {
    const u8* e = le<const u8*>(c, 0x20);
    for (u64 n = le<u64>(c, 0x28); n != 0; n--, e += 0x18)
        if (D(e, 0x14) == 0) return false;
    return true;
}
const void* registro18_busca(const void* ini, const void* fim, const u32* chave) noexcept {
    const u8* e = static_cast<const u8*>(ini);
    while (e != fim && D(e) != *chave) e += 0x18;
    return e;
}
u32 passos_tipo_ou_padrao(const void* c, u32 tipo) noexcept {
    const u8* ini = le<const u8*>(c, 0x20);
    const u8* fim = ini + le<i64>(c, 0x28) * 0x18;
    return registro18_busca(ini, fim, &tipo) != fim ? tipo : 0x1a;
}
void passo_estado_de_msg(void* o, const void* m) noexcept {
    copia_u32(o, 0, m, 0x18);
    const bool tem = (D(m, 0x10) & 2) != 0;
    if (tem) gr<u8>(o, 0x10, le<u8>(m, 0x1c));
    gr<u32>(o, 0x14, tem);
}
bool nivel_valido(u32 nivel, u32 se_1000) noexcept {
    switch (nivel) {
        case 0: case 100: case 200: case 300: case 400: case 3000: return true;
        case 1000: return se_1000 != 0;
        default: return false;
    }
}
i32 requisito_valido(const void* p) noexcept {
    if (le<i64>(p, 0x10) <= 0) return 0;
    const u32 t = D(p, 0);
    if (t == 1) return le<i32>(p, 4) >= 0 && nivel_valido(D(p, 8), 0);
    return t - 2 <= 4;
}
void requisito_aplica(void* o, const void* p) noexcept {
    if (!requisito_valido(p)) return;
    copia_u32(o, 0x20, p, 0);
    if (D(p, 0) != 1) return;
    gr<u32>(o, 0x20, 1);
    gr<u32>(o, 0x6c, D(p, 0x18) == 0);
    copia_u32(o, 0x38, p, 4);
    copia_u32(o, 0x28, p, 8);
}
i32 nivel_indice(i32 nivel) noexcept {
    return nivel >= 0 && nivel <= 400 && nivel % 100 == 0 ? nivel / 100 + 1 : -1;
}

// ---- registros POD ----
void quarteto_define(void* p, u32 a, u32 b, u32 c, u32 d) noexcept {
    gr<u32>(p, 0, a);
    gr<u32>(p, 4, b);
    gr<u32>(p, 8, c);
    gr<u32>(p, 0xc, d);
}
void quarteto_padrao(void* p) noexcept { quarteto_define(p, ~0u, 0, 0, 0); }
void quartetos_padrao(void* p) noexcept {
    for (i64 i = 0; i < 8; i++) quarteto_padrao(desl(p, 16 * i));
    gr<u64>(p, 0x80, ~0ull);
    gr<u64>(p, 0x88, ~0ull);
}
bool quartetos_iguais(const void* a, const void* b) noexcept { return std::memcmp(a, b, 0x90) == 0; }
void* item_inicia(void* p) noexcept {
    gr<u64>(p, 0, ~0ull);
    gr<u64>(p, 8, 0);
    gr<u64>(p, 0xa4, 0);
    gr<u32>(p, 0x10, ~0u);
    quartetos_padrao(desl(p, 0x14));
    return p;
}
void item_extra_inicia(void* p) noexcept {
    gr<u32>(p, 0, ~0u);
    gr<u64>(p, 8, 0);
    W(p, 0x10, -1.0f);
}
void* itens4_inicia(void* p) noexcept {
    for (i64 o : {0, 0xac, 0x158, 0x204}) item_inicia(desl(p, o));
    gr<u32>(p, 0x2b0, ~0u);
    item_extra_inicia(desl(p, 0x2b8));
    return p;
}
void* item_copia(void* d, const void* s) noexcept {
    if (d == s) return d;
    for (i64 o : {0xa4, 8, 0xc, 0xa8, 0x10}) copia_u32(d, o, s, o);
    std::memcpy(desl(d, 0x14), desl(s, 0x14), 0x90);
    return d;
}
bool item_igual(const void* a, const void* b) noexcept {
    const auto igual = [&](i64 o) { return D(a, o) == D(b, o); };
    if (!igual(0xa4) || !igual(8)) return false;
    if (D(a, 0xa4) != 0) return igual(0x10);
    return igual(0xa8) && igual(0x10) && igual(0xc) && quartetos_iguais(desl(a, 0x14), desl(b, 0x14));
}
void item_define(void* p, u32 c10, u32 c8, u32 cc, u32 ca8, const void* quartetos) noexcept {
    gr<u32>(p, 0x10, c10);
    gr<u32>(p, 8, c8);
    gr<u32>(p, 0xc, cc);
    std::memmove(desl(p, 0x14), quartetos, 0x90);
    gr<u32>(p, 0xa4, 0);
    gr<u32>(p, 0xa8, ca8);
}
void* registro_760_copia(void* d, const void* s) noexcept { return std::memmove(d, s, 0x760); }
void* evento_monta(void* o, const u64* a, const u64* b, const u32* c, const void* v16, const void* v12) noexcept {
    gr<u64>(o, 0, *a);
    std::memcpy(desl(o, 0xc), v12, 12);
    std::memcpy(desl(o, 0x20), v16, 16);
    gr<u32>(o, 0x30, *c);
    gr<u64>(o, 0x38, *b);
    return o;
}
void alvo_de_msg(void* o, const void* m) noexcept {
    const u32 f = D(m, 0x10);
    if (f & 1) {
        gr<u32>(o, 8, 0);
        copia_u32(o, 0, m, 0x18);
    } else if (f & 4) {
        gr<u64>(o, 0, le<u64>(m, 0x20));
        gr<u32>(o, 8, 2);
    } else if (f & 2) {
        gr<u32>(o, 8, 1);
        copia_u32(o, 0, m, 0x1c);
    }
    if (D(m, 0x10) & 8) copia_u32(o, 0xc, m, 0x28);
}

// ---- nomes ----
void nome_define(void* n, u64 p, const char* s) noexcept {
    gr<u64>(n, 0, p);
    str_copy_n(reinterpret_cast<char*>(desl(n, 8)), s, 0x200);
}
i32 nome_selecionado(const void* c, void* out) noexcept {
    const i32 i = le<i32>(c, 0x20);
    if (i == -1 || i >= le<i32>(c, 0x10)) return 0;
    const u8* e = le<const u8*>(c, 8) + static_cast<i64>(i) * 0x208;
    if (out != e) nome_copia(out, e);
    return 1;
}
void* nomeado_538f20(void* o, u32 tipo, const void* nome) noexcept {
    gr<u64>(o, 0, 0x141060b00ull);
    gr<u32>(o, 8, tipo);
    nome_copia(desl(o, 0x10), nome);
    for (i64 k : {0x218, 0x220, 0x228}) gr<u64>(o, k, 0);
    gr<u32>(o, 0x230, ~0u);
    gr<u32>(o, 0x234, 0);
    gr<u32>(o, 0x23c, 0);
    return o;
}
void* nomeado_5469e0(void* o, const void* nome, u64 dono) noexcept {
    gr<u64>(o, 0, 0x141061550ull);
    nome_copia(desl(o, 8), nome);
    gr<u64>(o, 0x228, dono);
    gr<u64>(o, 0x210, 0);
    gr<u64>(o, 0x218, 0);
    gr<u32>(o, 0x220, 0);
    return o;
}
void nome_e_valor_define(void* o, const void* nome, u32 v) noexcept {
    if (desl(o, 0x210) != nome) nome_copia(desl(o, 0x210), nome);
    gr<u32>(o, 0x418, v);
}
void* nomeado_55e070(void* o, const void* n1, const void* n2) noexcept {
    gr<u64>(o, 0, 0x141062578ull);
    nome_copia(desl(o, 8), n1);
    nome_copia(desl(o, 0x210), n2);
    for (i64 k : {0x418, 0x420, 0x428}) gr<u64>(o, k, 0);
    gr<u32>(o, 0x430, ~0u);
    gr<u32>(o, 0x434, 0);
    return o;
}
void* nomeado_5609e0(void* o, const void* nome, u8 b) noexcept {
    gr<u64>(o, 0, 0x141062bc0ull);
    nome_copia(desl(o, 8), nome);
    gr<u8>(o, 0x210, b);
    for (i64 k : {0x218, 0x220, 0x228}) gr<u64>(o, k, 0);
    return o;
}

// ---- estado com mascara de alteracao ----
void* estado_alvo(const void* c, void* out) noexcept {
    const bool tem = (D(c, 0x50) >> 10 & 1) != 0;
    // Com alvo, a original tambem grava em out+0xc 4 bytes nao inicializados da pilha.
    gr<u64>(out, 0, tem ? le<u64>(c, 0xb0) : 0);
    gr<u32>(out, 8, tem);
    return out;
}
void estado_define_alvo(void* c, const u64* id) noexcept {
    if ((D(c, 0x50) >> 10 & 1) && le<u64>(c, 0xb0) == *id) return;
    const u64 v = *id;
    marca(c, 0x400);
    gr<u64>(c, 0xb0, v);
}
void estado_define_valor94(void* c, u32 v) noexcept {
    if ((D(c, 0x50) >> 9 & 1) && D(c, 0x94) == v) return;
    marca(c, 0x200);
    gr<u32>(c, 0x94, v);
}
u32 estado_bit_d8(const void* c, u32 bit) noexcept { return D(c, 0xd8) >> (bit & 31) & 1; }
void estado_define_bit_d8(void* c, u32 bit, u32 v) noexcept {
    if (estado_bit_d8(c, bit) == v) return;
    const u32 m = 1u << (bit & 31), x = D(c, 0xd8);
    gr<u32>(c, 0xd8, v != 0 ? x | m : x & ~m);
    marca(c, 0x2000);
}
void estado_define_bit_f4(void* c, u32 bit, i32 liga) noexcept {
    const u32 m = 1u << (bit & 31), v = D(c, 0xf4), n = liga ? v | m : v & ~m;
    if (n != v) gr<u32>(c, 0x15c, 1);
    gr<u32>(c, 0x50, D(c, 0x50) | 0x40000);
    gr<u32>(c, 0xf4, n);
}
void estado_define_28_80(void* c, i32 liga) noexcept { bit_28(c, 0x80, liga != 0); }
void estado_define_28_40(void* c, i32 liga) noexcept { bit_28(c, 0x40, liga != 0); }
void estado_define_dc_20(void* c, i32 liga) noexcept { bit_dc(c, 0x20, liga != 0); }
void estado_limpa_dc_40(void* c, i32 on) noexcept { bit_dc(c, 0x40, on == 0); }
void estado_limpa_dc_08(void* c, i32 on) noexcept { bit_dc(c, 8, on == 0); }
void estado_modo_1(void* c) noexcept { modo_90(c, 1); }
void estado_modo_0(void* c) noexcept { modo_90(c, 0); }
void estado_modo_2(void* c) noexcept { modo_90(c, 2); }
void estado_define_110(void* c, u32 v) noexcept { valor_sempre(c, 0x110, v, 0x200000); }
void estado_define_114(void* c, u32 v) noexcept { valor_sempre(c, 0x114, v, 0x400000); }
void estado_define_124(void* c, u32 v) noexcept { valor_sempre(c, 0x124, v, 0x2000000); }
void vetor_u64_troca(void* v, i32 i, i32 j) noexcept {
    u64* a = le<u64*>(v);
    const u64 t = a[i];
    a[i] = a[j];
    a[j] = t;
}
void estado_remove_id(void* c, const u64* id) noexcept {
    const i32 n = le<i32>(c, 0xe8);
    const u64* v = le<const u64*>(c, 0xe0);
    for (i32 i = 0; i < n; i++) {
        if (v[i] != *id) continue;
        gr<u32>(c, 0x15c, 1);
        if (i != n - 1) vetor_u64_troca(desl(c, 0xe0), i, n - 1);
        gr<u32>(c, 0xe8, D(c, 0xe8) - 1);
        return;
    }
}
i32 estado_contem_id(const void* c, const u64* id) noexcept {
    const u64* v = le<const u64*>(c, 0xe0);
    for (i64 i = 0, n = le<i32>(c, 0xe8); i < n; i++)
        if (v[i] == *id) return 1;
    return 0;
}
i32 mascara_situacao(const void* o) noexcept {
    const u32 b = D(o, 0x54);
    if ((b & 1) && !(b & 6)) return 1;
    if ((b & 7) == 7) return 2;
    return !(b & 1) && (b & 2) ? 3 : 0;
}

// ---- colecoes ----
void* hash_u64_busca(const void* tab, void* out, const u64* chave) noexcept {
    const u64 k = *chave;
    return hash_busca(tab, out, fmix64(k), [k](const void* n) { return le<u64>(n, 8) == k; });
}
void* hash_u32_busca(const void* tab, void* out, const u32* chave) noexcept {
    const u32 k = *chave;
    return hash_busca(tab, out, fmix64(k), [k](const void* n) { return D(n, 8) == k; });
}
void* hash_id96_busca(const void* tab, void* out, const void* chave) noexcept {
    return hash_busca(tab, out, fnv1a_id96(chave), [=](const void* n) { return id96_igual(desl(n, 8), chave); });
}
void* mapa_30_valor(const void* o, const u64* chave) noexcept {
    void* r[3];
    hash_u64_busca(desl(o, 0x30), r, chave);
    return r[0] != nullptr ? desl(r[0], 0x10) : nullptr;
}
i32 mapa_70_contem_id96(const void* o, const u64* chave, const void* id96) noexcept {
    void* r[3];
    hash_u64_busca(desl(o, 0x70), r, chave);
    if (r[0] == nullptr) return 0;
    const void* tab = desl(r[0], 0x10);
    hash_id96_busca(tab, r, id96);
    return r[0] != nullptr;
}
i32 mapa_indireto_contem(const void* o, const u64* chave) noexcept {
    return conjunto_u64_contem(le<const void*>(le<const void*>(o, 8), 0x48), *chave);
}
i32 mapa_contem_o_atual(const void* o) noexcept { return conjunto_u64_contem(o, le<u64>(o, 0x10)); }
void* mapa_valor_de_508(const void* o) noexcept {
    const u32 k = D(o, 0x508);
    void* r[3];
    hash_u32_busca(desl(o, 8), r, &k);
    return r[0] != nullptr ? le<void*>(r[0], 0x10) : nullptr;
}
bool conjunto_u32_contem(const void* o, const u32* chave) noexcept {
    const u32 k = *chave;
    void* r[3];
    hash_busca(desl(o, 0xc78), r, fnv1a_u32(k), [k](const void* n) { return D(n, 8) == k; });
    return r[0] != nullptr;
}
i32 vetor_posicao_visivel(const void* o, const void* item) noexcept {
    return posicao(le<const void* const*>(o, 8), le<u64>(o, 0x10), item, le<const void*>(o, 0x150), true);
}
i32 vetor_posicao_120(const void* o, const void* item) noexcept {
    return posicao(le<const void* const*>(o, 0x120), le<u64>(o, 0x128), item, nullptr, false);
}
const u64* busca_u64(const u64* ini, const u64* fim, const u64* chave) noexcept {
    while (ini != fim && *ini != *chave) ini++;
    return ini;
}
bool vista_u64_contem(const void* vista, const u64* chave) noexcept {
    const u64* ini = le<const u64*>(vista, 0);
    const u64* fim = ini + le<u64>(vista, 8);
    return busca_u64(ini, fim, chave) != fim;
}
void* troca_ponteiro(void* p, void* const* novo) noexcept {
    void* n = *novo;
    void* v = le<void*>(p);
    gr<void*>(p, 0, n);
    return v;
}
void* move_ponteiros(void* ini, void* fim, void* out) noexcept {
    void* const nulo = nullptr;
    for (u8 *p = static_cast<u8*>(ini); p != fim; p += 8, out = desl(out, 8))
        gr<void*>(out, 0, troca_ponteiro(p, &nulo));
    return out;
}
void* copia_id96(const void* ini, const void* fim, void* out) noexcept {
    for (const u8* p = static_cast<const u8*>(ini); p != fim; p += 12, out = desl(out, 12))
        for (i64 k = 0; k < 12; k += 4) copia_u32(out, k, p, k);
    return out;
}
void* copia_bytes(const void* ini, const void* fim, void* out) noexcept {
    const i64 n = static_cast<const u8*>(fim) - static_cast<const u8*>(ini);
    if (n != 0) std::memmove(out, ini, static_cast<std::size_t>(n));
    return desl(out, n);
}

using Blocos14 = pool::Blocos<0x14>;
void* pool_14_elemento(const void* p, u16 i) noexcept { return Blocos14::em(p, i); }
void* pool_14_busca(const void* p, u32 id) noexcept { return pool::busca<Blocos14>(p, id); }
void pool_14_libera(void* p, void* e) noexcept { pool::libera<Blocos14>(p, e); }
void pool_14_libera_id(void* p, u32 id) noexcept { pool::libera_id<Blocos14>(p, id); }
void* pool_14_proximo(const void* p, u16* it, void** cur) noexcept {
    return pool::proximo_blocos<Blocos14>(p, it, cur);
}

// ---- predicados ----
bool tipo_52e500(i32 v) noexcept { return (v >= 10 && v <= 12) || v == 16 || v == 17; }
bool tipo_5300a0(i32 v) noexcept { return v == 3 || v == 4 || v == 0x15 || v == 0x16; }

// ---- construtores ----
void* servico_52b250_inicia(void* p, const void* dono) noexcept {
    gr<u64>(p, 0, 0x1410600d8ull);
    gr<const void*>(p, 8, dono);
    for (i64 o = 0x10; o <= 0xd8; o += 0x28) lista5(p, o);
    return p;
}
void* servico_55f880_inicia(void* p, const void* dono) noexcept {
    gr<u64>(p, 0, 0x1410629b0ull);
    gr<const void*>(p, 8, dono);
    for (i64 o : {0x10, 0x18, 0x20}) gr<u64>(p, o, 0);
    tabela(p, 0x28);
    for (i64 o = 0x48; o <= 0x160; o += 0x28) lista5(p, o);
    return p;
}
void* servico_527a40_inicia(void* p, const void* dono) noexcept {
    gr<u64>(p, 0, 0x14105fe58ull);
    gr<const void*>(p, 8, dono);
    for (i64 o = 0x10; o <= 0xd0; o += 0x20) tabela(p, o);
    for (i64 o : {0xf0, 0x1d8, 0x240, 0x3e8}) lista5(p, o);
    for (i64 o : {0x118, 0x158, 0x198, 0x200, 0x268, 0x2a8, 0x2e8, 0x328, 0x368, 0x3a8, 0x410, 0x450,
                  0x490, 0x4d0, 0x510, 0x550, 0x590, 0x5d0}) {
        lista4(p, o);
        lista4(p, o + 0x20);
    }
    return p;
}
void* registro_53e180_inicia(void* p) noexcept {
    std::memset(p, 0, 0x80);
    gr<u64>(p, 0x34, 1);
    gr<u32>(p, 0x3c, 1);
    gr<u32>(p, 0x40, 1);
    tabela(p, 0x80);
    gr<u64>(p, 0xa0, 0);
    return p;
}
void* registro_563a30_inicia(void* p) noexcept {
    gr<u64>(p, 0, 0x141063060ull);
    arvore(p, 8, 0x40);
    arvore(p, 0x60, 0x20);
    gr<u64>(p, 0xb8, 0);
    gr<u64>(p, 0xc0, 0);
    gr<u64>(p, 0xcc, 0);
    gr<u32>(p, 0xc8, 0);
    gr<u64>(p, 0xd4, 0);
    return p;
}
void registro_565760_zera(void* p) noexcept { std::memset(desl(p, 0xb0), 0, 0x34); }
void registro_5659a0_inicia(void* p) noexcept {
    gr<u32>(p, 0, ~0u);
    std::memset(desl(p, 4), 0, 16);
    registro_565760_zera(p);
    gr<u32>(p, 0xd18, 0);
}
void parametros_568710_padrao(void* d) noexcept {
    std::memset(d, 0, 0xa8);
    W(d, 0x14, 10.0f);
    W(d, 0x18, 70.0f);
    W(d, 0x1c, 1.0f);
    gr<u32>(d, 0x20, 1);
    gr<u64>(d, 0x5c, 1);
    gr<u32>(d, 0x88, 0x78);
    W(d, 0x2c, -3.0f);
}

}  // namespace d3priv
