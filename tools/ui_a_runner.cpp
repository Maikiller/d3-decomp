// PURE-CORE batch 4: differential of the ui_a leaves against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Criterion: see core_harness.hpp.
// Usage: ui_a_runner <exe> [N] [--seed S] [--so nome] [--jobs J]
#include "d3priv/ui_a.hpp"

#include "core_harness.hpp"
#include "core_pool_gen.hpp"

namespace {

using namespace d3priv;

u64 mix(u64 h) {
    h = (h ^ h >> 33) * 0xff51afd7ed558ccdull;
    h = (h ^ h >> 33) * 0xc4ceb9fe1a85ec53ull;
    return h ^ h >> 33;
}
u32 fnv(const void* p, int n) {
    u32 h = 0x811c9dc5u;
    for (int k = 0; k < n; k++) h = (h ^ static_cast<const u8*>(p)[k]) * 0x1000193u;
    return h;
}
// {n_buckets, buckets} at word w; buckets at wb (up to 8), nodes at wn with stride in words.
// chave(no) writes the key at no + 2 and returns the hash.
template <class C>
int gera_tab(Rng& r, float* m, Args& x, int w, int wb, int wn, int passo, int nmax, C chave) {
    const int nb = 1 << r.n(4), n = r.n(nmax + 1);
    poe<u64>(m, w, static_cast<u64>(nb));
    if (r.n(20)) x.ptr(m, w + 2, wb); else poe<u64>(m, w + 2, 0);
    int cauda[8];
    for (int b = 0; b < nb; b++) { poe<u64>(m, wb + 2 * b, 0); cauda[b] = wb + 2 * b; }
    for (int k = 0; k < n; k++) {
        const int no = wn + passo * k;
        const int b = static_cast<int>(chave(no) & static_cast<u64>(nb - 1));
        poe<u64>(m, no, 0);
        x.ptr(m, cauda[b], no);
        cauda[b] = no;
    }
    return n;
}
u64 sorteia(Rng& r) { return r.n(3) ? static_cast<u64>(r.n(12)) : r.n(2) ? r.g() : static_cast<u64>(r.n(12)) << 32; }
void id96(Rng& r, float* m, int w) {
    for (int k = 0; k < 3; k++) poe<u32>(m, w + k, static_cast<u32>(r.n(3) == 0));
}
void texto(Rng& r, float* m, int w, int nmax) {
    char* c = em<char>(m, w);
    const int n = r.n(nmax);
    for (int k = 0; k < n; k++) c[k] = static_cast<char>(1 + r.n(255));
    c[n] = '\0';
}
void nome(Rng& r, float* m, int w) {  // {ptr, char[0x200]}: ptr is only copied
    poe<u64>(m, w, r.g());
    texto(r, m, w + 2, r.n(10) == 0 ? 512 : 24);
}
void suja(Rng& r, float* m, Args& x, int n) { x.usado = n + 4; bytes_rand(r, m, 0, n); }

// {node, bucket, end} at 300: relative to the buffer; without buckets the output is just n * 8, compared raw.
u64 trio(float* m) {
    u64 h = 0;
    for (int k = 0; k < 3; k++) {
        const u64 v = pega<u64>(m, 300 + 2 * k);
        h = mix(h * 31 + (v <= 64 ? v : 1000 + rel(m, em<void*>(m, 300)[k])));
    }
    std::memset(m + 300, 0, 24);
    return h;
}

void testes(long N, u64 seed) {
    static char nomes[32][32];
    int k = 0;
    for (const auto& f : kFiltrosEventoUi) {
        std::snprintf(nomes[k], sizeof nomes[k], "filtro_evento_%llx", static_cast<unsigned long long>(f.va & 0xffffff));
        typedef MS i32 (*T)(void*, i32);
        roda(nomes[k++], N / 4, seed,
             [](Rng& r, float*, Args& x) { x.a = r.n(20) == 0 ? static_cast<i32>(r.w()) : r.n(0x42) - 1; },
             [&f](float* m, const Args& x) -> u64 { return static_cast<u64>(ORIG(T, f.va)(m, x.a)); },
             [&f](float*, const Args& x) -> u64 { return static_cast<u64>(filtro_evento_aceita(f, x.a)); }, ESTRITO);
    }
    typedef MS void (*V1)(void*);
    typedef MS void (*V2)(void*, const void*);
    typedef MS void* (*P1)(void*);
    typedef MS void* (*P2)(void*, const void*);
    typedef MS i32 (*I1)(const void*);
    typedef MS i32 (*I2)(const void*, const void*);
    typedef MS u8 (*B1)(const void*);
    typedef MS u8 (*B2)(const void*, const void*);
    typedef MS u32 (*U1)(const void*);
    {
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 1500;
            for (int b : {0, 750}) { bytes_rand(r, m, b + 0x4fc / 4, 6); bytes_rand(r, m, b + 0x9f8 / 4, 40); }
        };
        CASO("widget_copia_margens", N, g, ESTRITO, INT, (ORIG(V2, 0x140510110)(m, m + 750), 0), (widget_copia_margens(m, m + 750), 0));
        CASO("widget_copia_margens_b", N, g, ESTRITO, INT, (ORIG(V2, 0x14051b2f0)(m, m + 750), 0), (widget_copia_margens_b(m, m + 750), 0));
        auto g2 = [](Rng& r, float* m, Args& x) { suja(r, m, x, 16); };
        CASO("widget_base_inicia", N, g2, ESTRITO, INT, rel(m, ORIG(P1, 0x14051b600)(m)), rel(m, widget_base_inicia(m)));
    }
    {
        auto g = [](Rng& r, float* m, Args& x) { suja(r, m, x, 16); };
        CASO("fnv1a_id96", N, g, ESTRITO, INT, ORIG(U1, 0x1406e7ea0)(m), fnv1a_id96(m));
        CASO("chave_hash_id96_u32", N, g, ESTRITO, INT, ORIG(U1, 0x14051d610)(m), chave_hash_id96_u32(m));
        CASO("chave_hash_0_8", N, g, ESTRITO, INT, ORIG(U1, 0x140841e10)(m), chave_hash_0_8(m));
        CASO("chave_hash_0_8_10_14", N, g, ESTRITO, INT, ORIG(U1, 0x14051d640)(m), chave_hash_0_8_10_14(m));
        CASO("chave_hash_18_20_24_30", N, g, ESTRITO, INT, ORIG(U1, 0x14051d680)(m), chave_hash_18_20_24_30(m));
        auto g2 = [](Rng& r, float* m, Args& x) {
            suja(r, m, x, 60);
            for (int b : {0, 30}) { poe<u64>(m, b + 2, r.n(3) ? static_cast<u64>(r.n(3) - 1) : r.g()); poe<u32>(m, b + 19, r.w() | 0u); }
        };
        CASO("chave_tem_marca", N, g2, ESTRITO, INT, ORIG(I1, 0x1405277c0)(m), chave_tem_marca(m));
        CASO("chave_compara", N, g2, ESTRITO, INT, ORIG(I2, 0x140527830)(m, m + 30), chave_compara(m, m + 30));
        typedef MS u8 (*T)(const void*, const char*);
        auto g3 = [](Rng& r, float* m, Args& x) {
            texto(r, m, 10, 12);
            const int n = static_cast<int>(std::strlen(em<char>(m, 10)));
            std::memcpy(m + 20, m + 10, 16);
            if (r.n(3) == 0) em<char>(m, 20)[r.n(12)] ^= 1;
            x.ptr(m, 0, 20);
            poe<u64>(m, 2, static_cast<u64>(r.n(4) ? n : r.n(12)));
        };
        CASO("texto_vista_difere", N, g3, ESTRITO, INT, ORIG(T, 0x140569900)(m, em<char>(m, 10)), texto_vista_difere(m, em<char>(m, 10)));
    }
    {
        auto g = [](Rng& r, float* m, Args& x) {  // c 0, id 12, steps 20
            const int n = r.n(6), modo = r.n(3);
            poe<u32>(m, 6, static_cast<u32>(r.n(4) ? 1 : r.n(4)));
            x.ptr(m, 8, 20);
            poe<u64>(m, 10, static_cast<u64>(n));
            id96(r, m, 12);
            poe<u32>(m, 16, static_cast<u32>(r.n(4)));
            for (int i = 0; i < 6; i++) {
                const int e = 20 + 6 * i;
                poe<u32>(m, e, static_cast<u32>(r.n(4)));
                id96(r, m, e + 1);
                poe<u32>(m, e + 4, (r.w() << 8) | static_cast<u32>(modo == 1 ? r.n(8) != 0 : r.n(2)));
                poe<u32>(m, e + 5, modo == 0 ? 0u : static_cast<u32>(r.n(modo == 1 ? 9 : 2)));
                if (modo == 0 && r.n(10) == 0) poe<u32>(m, e + 5, 1);
            }
        };
        CASO("passos_busca", N, g, ESTRITO, INT, rel(m, ORIG(P2, 0x140520cb0)(m, m + 12)), rel(m, passos_busca(m, m + 12)));
        CASO("passos_concluidos", N, g, ESTRITO, INT, ORIG(B1, 0x140521e90)(m), passos_concluidos(m));
        CASO("passos_nenhum_ativo", N, g, ESTRITO, INT, ORIG(B1, 0x140521ee0)(m), passos_nenhum_ativo(m));
        CASO("passos_todos_ativos", N, g, ESTRITO, INT, ORIG(B1, 0x140521f10)(m), passos_todos_ativos(m));
        typedef MS u32 (*T)(const void*, u32);
        CASO("passos_tipo_ou_padrao", N, g, ESTRITO, INT, ORIG(T, 0x14052b4f0)(m, pega<u32>(m, 16)), passos_tipo_ou_padrao(m, pega<u32>(m, 16)));
        typedef MS const void* (*T2)(const void*, const void*, const u32*);
        CASO("registro18_busca", N, g, ESTRITO, INT, rel(m, ORIG(T2, 0x140324ed0)(m + 20, m + 20 + 6 * pega<i32>(m, 10), em<u32>(m, 16))),
             rel(m, registro18_busca(m + 20, m + 20 + 6 * pega<i32>(m, 10), em<u32>(m, 16))));
    }
    {
        auto g = [](Rng& r, float* m, Args& x) {  // o 0, p/m 40
            suja(r, m, x, 60);
            poe<u64>(m, 44, r.n(4) ? r.g() >> 1 : static_cast<u64>(r.n(3) - 1));
            poe<u32>(m, 40, static_cast<u32>(r.n(3) ? 1 : r.n(9) - 1));
            poe<i32>(m, 41, r.n(5) - 1);
            poe<i32>(m, 42, r.n(8) == 0 ? r.n(5000) : 100 * (r.n(3) ? r.n(6) : 10 * r.n(4)));
            poe<i32>(m, 46, r.n(2));
        };
        CASO("passo_estado_de_msg", N, g, ESTRITO, INT, (ORIG(V2, 0x140521d80)(m, m + 40), 0), (passo_estado_de_msg(m, m + 40), 0));
        CASO("requisito_valido", N, g, ESTRITO, INT, ORIG(I1, 0x1405220c0)(m + 40), requisito_valido(m + 40));
        CASO("requisito_aplica", N, g, ESTRITO, INT, (ORIG(V2, 0x140521e30)(m, m + 40), 0), (requisito_aplica(m, m + 40), 0));
        CASO("alvo_de_msg", N, g, ESTRITO, INT, (ORIG(V2, 0x14052bee0)(m, m + 40), 0), (alvo_de_msg(m, m + 40), 0));
        typedef MS u8 (*T)(u32, u32);
        typedef MS i32 (*T2)(void*, i32);
        typedef MS u8 (*T3)(i32);
        auto g2 = [](Rng& r, float*, Args& x) { x.a = r.n(4) == 0 ? r.n(6000) - 500 : 100 * (r.n(2) ? r.n(8) - 1 : 10 * r.n(5)); x.b = r.n(3); };
        CASO("nivel_valido", N, g2, ESTRITO, INT, ORIG(T, 0x1406ee0c0)(static_cast<u32>(x.a), static_cast<u32>(x.b)) != 0, nivel_valido(static_cast<u32>(x.a), static_cast<u32>(x.b)));
        CASO("nivel_indice", N, g2, ESTRITO, INT, static_cast<u32>(ORIG(T2, 0x140560380)(m, x.a)), static_cast<u32>(nivel_indice(x.a)));
        auto g3 = [](Rng& r, float*, Args& x) { x.a = r.n(20) == 0 ? static_cast<i32>(r.w()) : r.n(34) - 2; };
        CASO("tipo_52e500", N, g3, ESTRITO, INT, ORIG(T3, 0x14052e500)(x.a), tipo_52e500(x.a));
        CASO("tipo_5300a0", N, g3, ESTRITO, INT, ORIG(T3, 0x1405300a0)(x.a), tipo_5300a0(x.a));
    }
    {
        auto g = [](Rng& r, float* m, Args& x) { suja(r, m, x, 180); };
        typedef MS void (*T5)(void*, u32, u32, u32, u32);
        CASO("quarteto_define", N, g, ESTRITO, INT, (ORIG(T5, 0x140735520)(m, 0x80000001u, 2, 3, pega<u32>(m, 9)), 0), (quarteto_define(m, 0x80000001u, 2, 3, pega<u32>(m, 9)), 0));
        CASO("quarteto_padrao", N, g, ESTRITO, INT, (ORIG(V1, 0x140735540)(m), 0), (quarteto_padrao(m), 0));
        CASO("quartetos_padrao", N, g, ESTRITO, INT, (ORIG(V1, 0x140735390)(m), 0), (quartetos_padrao(m), 0));
        CASO("item_inicia", N, g, ESTRITO, INT, rel(m, ORIG(P1, 0x1405224a0)(m)), rel(m, item_inicia(m)));
        CASO("item_extra_inicia", N, g, ESTRITO, INT, (ORIG(V1, 0x140522540)(m), 0), (item_extra_inicia(m), 0));
        CASO("itens4_inicia", N, g, ESTRITO, INT, rel(m, ORIG(P1, 0x1405224e0)(m)), rel(m, itens4_inicia(m)));
        typedef MS void (*T6)(void*, u32, u32, u32, u32, const void*);
        CASO("item_define", N, g, ESTRITO, INT, (ORIG(T6, 0x140522c10)(m, pega<u32>(m, 100), 7, 8, 9, m + 50), 0), (item_define(m, pega<u32>(m, 100), 7, 8, 9, m + 50), 0));
        auto g2 = [](Rng& r, float* m, Args& x) {
            suja(r, m, x, 90);
            poe<u32>(m, 41, static_cast<u32>(r.n(2)));
            std::memcpy(m + 45, m, 45 * 4);
            if (r.n(2)) em<u32>(m, 45)[r.n(43)] ^= 1u << r.n(32);
            if (r.n(3) == 0) { static const int c[] = {2, 3, 4, 41, 42, 5, 40}; em<u32>(m, 45)[c[r.n(7)]] ^= 1; }
            x.a = r.n(8) == 0;
        };
        CASO("quartetos_iguais", N, g2, ESTRITO, INT, ORIG(B2, 0x140734e30)(m + 5, m + 50), quartetos_iguais(m + 5, m + 50));
        CASO("item_igual", N, g2, ESTRITO, INT, ORIG(B2, 0x1405225f0)(m, m + 45), item_igual(m, m + 45));
        CASO("item_copia", N, g, ESTRITO, INT, rel(m, ORIG(P2, 0x140522560)(m, m + 60)), rel(m, item_copia(m, m + 60)));
        auto g3 = [](Rng& r, float* m, Args& x) { suja(r, m, x, 0x760 / 2); };
        CASO("registro_760_copia", N / 4, g3, ESTRITO, INT, rel(m, ORIG(P2, 0x14056b920)(m, m + 0x760 / 4)), rel(m, registro_760_copia(m, m + 0x760 / 4)));
        typedef MS void* (*T7)(void*, const u64*, const u64*, const u32*, const void*, u64, const void*);
        CASO("evento_monta", N, g, ESTRITO, INT, rel(m, ORIG(T7, 0x140534980)(m, em<u64>(m, 20), em<u64>(m, 22), em<u32>(m, 24), m + 26, 5, m + 30)),
             rel(m, evento_monta(m, em<u64>(m, 20), em<u64>(m, 22), em<u32>(m, 24), m + 26, m + 30)));
    }
    {
        constexpr int A = 300, B = 440;  // names at A and B
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 580;
            bytes_rand(r, m, 0, 290);
            nome(r, m, A); nome(r, m, B);
            x.a = static_cast<i32>(r.w()); x.b = r.n(6) == 0;
        };
        typedef MS void (*T3)(void*, u64, const char*);
        typedef MS void* (*TN)(void*, u32, const void*);
        typedef MS void* (*TO)(void*, const void*, u64);
        typedef MS void (*TV)(void*, const void*, u32);
        typedef MS void* (*T2N)(void*, const void*, const void*);
        typedef MS void* (*TB)(void*, const void*, u8);
        CASO("nome_define", N / 4, g, ESTRITO, INT, (ORIG(T3, 0x1401ba4e0)(m, 0x1122334455667788ull, em<char>(m, A + 2)), 0), (nome_define(m, 0x1122334455667788ull, em<char>(m, A + 2)), 0));
        CASO("nomeado_538f20", N / 4, g, ESTRITO, INT, rel(m, ORIG(TN, 0x140538f20)(m, static_cast<u32>(x.a), m + A)), rel(m, nomeado_538f20(m, static_cast<u32>(x.a), m + A)));
        CASO("nomeado_5469e0", N / 4, g, ESTRITO, INT, rel(m, ORIG(TO, 0x1405469e0)(m, m + A, static_cast<u64>(x.a))), rel(m, nomeado_5469e0(m, m + A, static_cast<u64>(x.a))));
        CASO("nome_e_valor_define", N / 4, g, ESTRITO, INT, (ORIG(TV, 0x140548d00)(m, x.b ? m + 0x210 / 4 : m + A, static_cast<u32>(x.a)), 0), (nome_e_valor_define(m, x.b ? m + 0x210 / 4 : m + A, static_cast<u32>(x.a)), 0));
        CASO("nomeado_55e070", N / 4, g, ESTRITO, INT, rel(m, ORIG(T2N, 0x14055e070)(m, m + A, m + B)), rel(m, nomeado_55e070(m, m + A, m + B)));
        CASO("nomeado_5609e0", N / 4, g, ESTRITO, INT, rel(m, ORIG(TB, 0x1405609e0)(m, m + A, static_cast<u8>(x.a))), rel(m, nomeado_5609e0(m, m + A, static_cast<u8>(x.a))));
        typedef MS i32 (*TS)(const void*, void*);
        auto g2 = [](Rng& r, float* m, Args& x) {  // c 0, out 20, items 160
            x.usado = 160 + 130 * 3 + 4;
            bytes_rand(r, m, 0, 158);
            for (int i = 0; i < 3; i++) nome(r, m, 160 + 130 * i);
            x.ptr(m, 2, 160);
            poe<i32>(m, 4, r.n(4)); poe<i32>(m, 8, r.n(5) - 1);
            x.b = r.n(5) == 0 ? 160 + 130 * r.n(3) : 20;
        };
        CASO("nome_selecionado", N / 4, g2, ESTRITO, INT, ORIG(TS, 0x140523230)(m, m + x.b), nome_selecionado(m, m + x.b));
    }
    {
        // c 0..99, id 100, ids 104..
        auto g = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 0, 100);
            for (int w : {0x15c / 4, 0x158 / 4}) poe<u32>(m, w, static_cast<u32>(r.n(2)));
            const int n = r.n(20) == 0 ? -1 : r.n(8);
            for (int i = 0; i < 9; i++) poe<u64>(m, 104 + 2 * i, static_cast<u64>(r.n(6)));
            poe<u64>(m, 100, static_cast<u64>(r.n(6)));
            if (r.n(2)) poe<u64>(m, 0xb0 / 4, pega<u64>(m, 100));
            x.ptr(m, 0xe0 / 4, 104);
            poe<i32>(m, 0xe8 / 4, n);
            poe<u32>(m, 0x90 / 4, static_cast<u32>(r.n(4)));
            x.a = r.n(4) == 0 ? static_cast<i32>(r.w()) : r.n(3);
            if (r.n(4) == 0) for (int o : {0x94, 0x110, 0x114, 0x124}) poe<i32>(m, o / 4, x.a);
            x.b = r.n(40); x.c = r.n(9); x.d = r.n(9);
        };
        typedef MS void (*TU)(void*, u32);
        typedef MS void (*TUU)(void*, u32, u32);
        typedef MS u32 (*TB)(const void*, u32);
        #define SET(f, va) CASO(#f, N, g, ESTRITO, INT, (ORIG(TU, va)(m, static_cast<u32>(x.a)), 0), (f(m, static_cast<decltype(x.a)>(x.a)), 0))
        SET(estado_define_28_80, 0x140524b50);
        SET(estado_define_28_40, 0x140525a50);
        SET(estado_define_dc_20, 0x140525080);
        SET(estado_limpa_dc_40, 0x1405259d0);
        SET(estado_limpa_dc_08, 0x140525a10);
        #undef SET
        #define SET(f, va) CASO(#f, N, g, ESTRITO, INT, (ORIG(TU, va)(m, static_cast<u32>(x.a)), 0), (f(m, static_cast<u32>(x.a)), 0))
        SET(estado_define_valor94, 0x140524b20);
        SET(estado_define_110, 0x140525210);
        SET(estado_define_114, 0x140525250);
        SET(estado_define_124, 0x1405252b0);
        #undef SET
        CASO("estado_modo_1", N, g, ESTRITO, INT, (ORIG(V1, 0x140524b90)(m), 0), (estado_modo_1(m), 0));
        CASO("estado_modo_0", N, g, ESTRITO, INT, (ORIG(V1, 0x140524bc0)(m), 0), (estado_modo_0(m), 0));
        CASO("estado_modo_2", N, g, ESTRITO, INT, (ORIG(V1, 0x140524bf0)(m), 0), (estado_modo_2(m), 0));
        CASO("estado_bit_d8", N, g, ESTRITO, INT, ORIG(TB, 0x1405244e0)(m, static_cast<u32>(x.b)), estado_bit_d8(m, static_cast<u32>(x.b)));
        CASO("estado_define_bit_d8", N, g, ESTRITO, INT, (ORIG(TUU, 0x140525a80)(m, static_cast<u32>(x.b), static_cast<u32>(x.a)), 0), (estado_define_bit_d8(m, static_cast<u32>(x.b), static_cast<u32>(x.a)), 0));
        CASO("estado_define_bit_f4", N, g, ESTRITO, INT, (ORIG(TUU, 0x140524440)(m, static_cast<u32>(x.b), static_cast<u32>(x.a)), 0), (estado_define_bit_f4(m, static_cast<u32>(x.b), x.a), 0));
        // out+0xc receives stack garbage in the original when there is a target: excluded from the comparison.
        CASO("estado_alvo", N, g, ESTRITO, INT, ([&] { const u64 v = rel(m, ORIG(P2, 0x140523c50)(m, m + 130)); poe<u32>(m, 133, 0); return v; }()),
             ([&] { const u64 v = rel(m, estado_alvo(m, m + 130)); poe<u32>(m, 133, 0); return v; }()));
        CASO("estado_define_alvo", N, g, ESTRITO, INT, (ORIG(V2, 0x1405248d0)(m, m + 100), 0), (estado_define_alvo(m, em<u64>(m, 100)), 0));
        CASO("estado_remove_id", N, g, ESTRITO, INT, (ORIG(V2, 0x140524740)(m, m + 100), 0), (estado_remove_id(m, em<u64>(m, 100)), 0));
        CASO("estado_contem_id", N, g, ESTRITO, INT, ORIG(I2, 0x140525bc0)(m, m + 100), estado_contem_id(m, em<u64>(m, 100)));
        typedef MS void (*TT)(void*, i32, i32);
        CASO("vetor_u64_troca", N, g, ESTRITO, INT, (ORIG(TT, 0x1402a7b70)(m + 0xe0 / 4, x.c, x.d), 0), (vetor_u64_troca(m + 0xe0 / 4, x.c, x.d), 0));
        CASO("mascara_situacao", N, g, ESTRITO, INT, ORIG(I1, 0x140529a10)(m), mascara_situacao(m));
    }
    {
        // search keys at 0 (u64/u32) and 4 (id96); object at 10; buckets 400; nodes 420
        #define TAB(nome_, off, chave_, eo, en)                                                  \
            CASO(nome_, N, ([](Rng& r, float* m, Args& x) {                                      \
                x.usado = 700;                                                                   \
                u64 alvo = sorteia(r);                                                           \
                id96(r, m, 4);                                                                   \
                const int n = gera_tab(r, m, x, 10 + (off) / 4, 400, 420, 8, 10, [&](int no) -> u64 { \
                    poe<u64>(m, no + 4, r.g());                                                  \
                    chave_                                                                       \
                });                                                                              \
                if (n && r.n(3)) alvo = pega<u64>(m, 420 + 8 * r.n(n) + 2);                      \
                poe<u64>(m, 0, alvo);                                                            \
            }), ESTRITO, INT, eo, en)
        #define K64 const u64 c = sorteia(r); poe<u64>(m, no + 2, c); return mix(c);
        #define K32 const u32 c = static_cast<u32>(sorteia(r)); poe<u32>(m, no + 2, c); return mix(c);
        #define K32F const u32 c = static_cast<u32>(sorteia(r)); poe<u32>(m, no + 2, c); return fnv(&c, 4);
        #define K96 id96(r, m, no + 2); return fnv(m + no + 2, 12);
        typedef MS void* (*T3)(const void*, void*, const void*);
        TAB("hash_u64_busca", 0, K64, (ORIG(T3, 0x1403e3d70)(m + 10, m + 300, m), trio(m)),
            (hash_u64_busca(m + 10, m + 300, em<u64>(m, 0)), trio(m)));
        TAB("hash_u32_busca", 0, K32, (ORIG(T3, 0x140537de0)(m + 10, m + 300, m), trio(m)),
            (hash_u32_busca(m + 10, m + 300, em<u32>(m, 0)), trio(m)));
        TAB("hash_id96_busca", 0, K96, (ORIG(T3, 0x14052b180)(m + 10, m + 300, m + 4), trio(m)),
            (hash_id96_busca(m + 10, m + 300, m + 4), trio(m)));
        TAB("mapa_30_valor", 0x30, K64, rel(m, ORIG(P2, 0x140529b50)(m + 10, m)), rel(m, mapa_30_valor(m + 10, em<u64>(m, 0))));
        TAB("mapa_contem_o_atual", 0x58, K64, (poe<u64>(m, 14, pega<u64>(m, 0)), ORIG(I1, 0x140527720)(m + 10)), (poe<u64>(m, 14, pega<u64>(m, 0)), mapa_contem_o_atual(m + 10)));
        auto gi = [](Rng& r, float* m, Args& x) {  // o 0, a 10, b 30, key 6
            x.usado = 700;
            x.ptr(m, 2, 10); x.ptr(m, 10 + 0x48 / 4, 40);
            const int n = gera_tab(r, m, x, 40 + 0x58 / 4, 400, 420, 8, 10, [&](int no) -> u64 { K64 });
            poe<u64>(m, 6, n && r.n(3) ? pega<u64>(m, 420 + 8 * r.n(n) + 2) : sorteia(r));
        };
        CASO("mapa_indireto_contem", N, gi, ESTRITO, INT, ORIG(I2, 0x140529fd0)(m, m + 6), mapa_indireto_contem(m, em<u64>(m, 6)));
        // 535cc0: tab at +8, key at +0x508, value (any u64) at node+0x10
        auto g5 = [](Rng& r, float* m, Args& x) {
            x.usado = 700;
            const int n = gera_tab(r, m, x, 2, 400, 420, 8, 10, [&](int no) -> u64 { poe<u64>(m, no + 4, r.g()); K32 });
            poe<u32>(m, 0x508 / 4, n && r.n(3) ? pega<u32>(m, 420 + 8 * r.n(n) + 2) : static_cast<u32>(sorteia(r)));
        };
        CASO("mapa_valor_de_508", N, g5, ESTRITO, INT, reinterpret_cast<u64>(ORIG(P1, 0x140535cc0)(m)), reinterpret_cast<u64>(mapa_valor_de_508(m)));
        auto g6 = [](Rng& r, float* m, Args& x) {
            x.usado = 1100;
            const int n = gera_tab(r, m, x, 0xc78 / 4, 900, 920, 8, 10, [&](int no) -> u64 { K32F });
            poe<u32>(m, 0, n && r.n(3) ? pega<u32>(m, 920 + 8 * r.n(n) + 2) : static_cast<u32>(sorteia(r)));
        };
        CASO("conjunto_u32_contem", N, g6, ESTRITO, INT, ORIG(B2, 0x1405731d0)(m, m), conjunto_u32_contem(m, em<u32>(m, 0)));
        // 529e10: u64 map at +0x70, each value is another id96 table (nb/buckets at node+0x10)
        auto g7 = [](Rng& r, float* m, Args& x) {
            x.usado = 1100;
            id96(r, m, 4);
            int q = 0;
            const int n = gera_tab(r, m, x, 10 + 0x70 / 4, 400, 420, 8, 4, [&](int no) -> u64 {
                const int base = 480 + 120 * q++;
                gera_tab(r, m, x, no + 4, base, base + 20, 8, 10, [&](int no) -> u64 { K96 });
                K64
            });
            poe<u64>(m, 0, n && r.n(6) ? pega<u64>(m, 420 + 8 * r.n(n) + 2) : sorteia(r));
        };
        typedef MS i32 (*I3)(const void*, const void*, const void*);
        CASO("mapa_70_contem_id96", N, g7, ESTRITO, INT, ORIG(I3, 0x140529e10)(m + 10, m, m + 4), mapa_70_contem_id96(m + 10, em<u64>(m, 0), m + 4));
    }
    {
        // array at 120; items = small values used as opaque pointer
        auto g = [](Rng& r, float* m, Args& x) {
            for (int i = 0; i < 12; i++) poe<u64>(m, 120 + 2 * i, static_cast<u64>(r.n(7)));
            const u64 n = static_cast<u64>(r.n(12));
            x.ptr(m, 0, 120); poe<u64>(m, 2, n);                       // vista_u64
            x.ptr(m, 10 + 2, 120); poe<u64>(m, 10 + 4, n);             // +8, +0x10
            x.ptr(m, 10 + 0x120 / 4, 120); poe<u64>(m, 10 + 0x128 / 4, n);
            poe<u64>(m, 10 + 0x150 / 4, static_cast<u64>(r.n(7)));
            poe<u64>(m, 6, static_cast<u64>(r.n(8)));
            x.a = static_cast<int>(n); x.b = r.n(12);
        };
        #define ITEM reinterpret_cast<const void*>(pega<u64>(m, 6))
        CASO("vetor_posicao_visivel", N, g, ESTRITO, INT, static_cast<u32>(ORIG(I2, 0x140554c50)(m + 10, ITEM)), static_cast<u32>(vetor_posicao_visivel(m + 10, ITEM)));
        CASO("vetor_posicao_120", N, g, ESTRITO, INT, static_cast<u32>(ORIG(I2, 0x140554c90)(m + 10, ITEM)), static_cast<u32>(vetor_posicao_120(m + 10, ITEM)));
        typedef MS const u64* (*T)(const u64*, const u64*, const u64*);
        CASO("busca_u64", N, g, ESTRITO, INT, rel(m, ORIG(T, 0x14055d770)(em<u64>(m, 120), em<u64>(m, 120 + 2 * x.a), em<u64>(m, 6))), rel(m, busca_u64(em<u64>(m, 120), em<u64>(m, 120 + 2 * x.a), em<u64>(m, 6))));
        CASO("vista_u64_contem", N, g, ESTRITO, INT, ORIG(B2, 0x14055e000)(m, m + 6), vista_u64_contem(m, em<u64>(m, 6)));
        typedef MS void* (*TX)(void*, void* const*);
        CASO("troca_ponteiro", N, g, ESTRITO, INT, reinterpret_cast<u64>(ORIG(TX, 0x140299040)(m + 6, em<void*>(m, 122))), reinterpret_cast<u64>(troca_ponteiro(m + 6, em<void*>(m, 122))));
        typedef MS void* (*T3)(void*, void*, void*);
        CASO("move_ponteiros", N, g, ESTRITO, INT, rel(m, ORIG(T3, 0x140538d60)(m + 120, m + 120 + 2 * x.a, m + 160)), rel(m, move_ponteiros(m + 120, m + 120 + 2 * x.a, m + 160)));
        CASO("copia_id96", N, g, ESTRITO, INT, rel(m, ORIG(T3, 0x140569e80)(m + 120, m + 120 + 3 * (x.a / 2), m + 160)), rel(m, copia_id96(m + 120, m + 120 + 3 * (x.a / 2), m + 160)));
        CASO("copia_bytes", N, g, ESTRITO, INT, rel(m, ORIG(T3, 0x140569f90)(m + 120, m + 120 + x.a, m + 115 + x.b)), rel(m, copia_bytes(m + 120, m + 120 + x.a, m + 115 + x.b)));
    }
    {
        typedef MS void* (*T)(const void*, u32);
        auto g = [](Rng& r, float* m, Args& x) { gera_pool(r, m, x, 5, true, 8); };
        CASO("pool_14_elemento", N, g, ESTRITO, INT, rel(m, ORIG(T, 0x14052c090)(m, 0xabc0000u | static_cast<u32>(x.b))), rel(m, pool_14_elemento(m, static_cast<std::uint16_t>(x.b))));
        t_busca("pool_14_busca", N, seed, 0x14052c0d0, pool_14_busca, 5, true, 8);
        t_libera("pool_14_libera", N, seed, 0x14052bfc0, pool_14_libera, 5, true, 8);
        t_libera_id("pool_14_libera_id", N, seed, 0x14052c060, pool_14_libera_id, 5, true, 8);
        t_proximo("pool_14_proximo", N, seed, 0x14052c110, pool_14_proximo, 5, true, 8);
    }
    {
        // Constructors: the words that receive a pointer to the object itself go into x.p.
        auto g52b = [](Rng& r, float* m, Args& x) {
            suja(r, m, x, 0x100 / 4 + 4);
            x.ptr(m, 2, 0);
            for (int o = 0x10; o <= 0xd8; o += 0x28) { x.ptr(m, o / 4 + 2, 0); x.ptr(m, o / 4 + 4, 0); }
        };
        CASO("servico_52b250_inicia", N / 4, g52b, ESTRITO, INT, rel(m, ORIG(P2, 0x14052b250)(m, m)), rel(m, servico_52b250_inicia(m, m)));
        auto g55f = [](Rng& r, float* m, Args& x) {
            suja(r, m, x, 0x188 / 4 + 4);
            x.ptr(m, 2, 0);
            for (int o = 0x48; o <= 0x160; o += 0x28) { x.ptr(m, o / 4 + 2, 0); x.ptr(m, o / 4 + 4, 0); }
        };
        CASO("servico_55f880_inicia", N / 4, g55f, ESTRITO, INT, rel(m, ORIG(P2, 0x14055f880)(m, m)), rel(m, servico_55f880_inicia(m, m)));
        auto g527 = [](Rng& r, float* m, Args& x) {
            suja(r, m, x, 0x610 / 4 + 4);
            x.ptr(m, 2, 0);
            auto l = [&](int o) { x.ptr(m, o / 4 + 2, 0); x.ptr(m, o / 4 + 4, 0); };
            for (int o : {0xf0, 0x1d8, 0x240, 0x3e8}) l(o);
            for (int o : {0x118, 0x158, 0x198, 0x200, 0x268, 0x2a8, 0x2e8, 0x328, 0x368, 0x3a8, 0x410, 0x450,
                          0x490, 0x4d0, 0x510, 0x550, 0x590, 0x5d0}) { l(o); l(o + 0x20); }
        };
        CASO("servico_527a40_inicia", N / 4, g527, ESTRITO, INT, rel(m, ORIG(P2, 0x140527a40)(m, m)), rel(m, servico_527a40_inicia(m, m)));
        auto g53e = [](Rng& r, float* m, Args& x) { suja(r, m, x, 60); };
        CASO("registro_53e180_inicia", N, g53e, ESTRITO, INT, rel(m, ORIG(P1, 0x14053e180)(m)), rel(m, registro_53e180_inicia(m)));
        CASO("registro_565760_zera", N, g53e, ESTRITO, INT, (ORIG(V1, 0x140565760)(m), 0), (registro_565760_zera(m), 0));
        CASO("parametros_568710_padrao", N, g53e, ESTRITO, INT, (ORIG(V2, 0x140568710)(nullptr, m), 0), (parametros_568710_padrao(m), 0));
        auto g563 = [](Rng& r, float* m, Args& x) { suja(r, m, x, 60); x.ptr(m, 8, 0); x.ptr(m, 0x78 / 4, 0); };
        CASO("registro_563a30_inicia", N, g563, ESTRITO, INT, rel(m, ORIG(P1, 0x140563a30)(m)), rel(m, registro_563a30_inicia(m)));
        auto g565 = [](Rng& r, float* m, Args& x) { suja(r, m, x, 0xd20 / 4); };
        CASO("registro_5659a0_inicia", N / 4, g565, ESTRITO, INT, (ORIG(V1, 0x1405659a0)(m), 0), (registro_5659a0_inicia(m), 0));
    }
}

}  // namespace

int main(int argc, char** argv) { return principal(argc, argv, testes); }
