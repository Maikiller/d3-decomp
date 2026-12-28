// PURE-CORE batch 2: differential of the fita_a leaves against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Criterion: see core_harness.hpp.
// Usage: fita_a_runner <exe> [N] [--seed S] [--so nome] [--jobs J]
#include "d3priv/fita_a.hpp"

#include "core_harness.hpp"

namespace {

using namespace d3priv;

void verts(Rng& r, float* m, int w, int n) {  // 21 words per vertex
    for (int i = 0; i < n; i++) {
        vec(r, m, w + 21 * i, 16, 10.0f);
        poe<i32>(m, w + 21 * i + 16, r.n(4));
        bytes_rand(r, m, w + 21 * i + 17, 4);
    }
}
void xform(Rng& r, float* m, int w) {
    quat(r, m, w);
    vec(r, m, w + 4, 3, 20.0f);
    m[w + 7] = fv(r, 0.2f, 3.0f);
}
template <class P>
void t_padrao(const char* nome, long N, u64 seed, u64 va, P nossa) {
    typedef MS void (*T)(void*, void*);
    roda(nome, N, seed, [](Rng& r, float* m, Args&) { bytes_rand(r, m, 0, 64); },
         [=](float* m, const Args&) -> u64 { ORIG(T, va)(nullptr, m); return 0; },
         [=](float* m, const Args&) -> u64 { nossa(m); return 0; }, ESTRITO);
}
// Variant key in w (16 words); texts at 600 + 8*t, reps at 560 + 4*t (t = 0..3)
void chave(Rng& r, float* m, Args& x, int w) {
    bytes_rand(r, m, w, 2);
    poe<u32>(m, w + 2, static_cast<u32>(r.n(8) == 0 ? r.n(5) : 1 + r.n(2)));
    for (int k = 3; k < 10; k++) poe<u32>(m, w + k, static_cast<u32>(r.n(12) == 0));
    const int t = r.n(4);
    x.ptr(m, w + 10, 560 + 4 * t);
    x.ptr(m, w + 12, 600 + 8 * (r.n(4) ? t : r.n(4)));
}
void textos(Rng& r, float* m) {
    for (int t = 0; t < 4; t++) {
        const int n = r.n(3) ? 3 : r.n(5);
        bytes_rand(r, m, 560 + 4 * t, 4);
        poe<u64>(m, 562 + 4 * t, static_cast<u64>(n));
        char* c = em<char>(m, 600 + 8 * t);
        for (int k = 0; k < 31; k++) c[k] = k < n ? static_cast<char>(r.n(3) ? 'a' : 0xc3) : '\0';
        c[31] = '\0';
    }
}

void testes(long N, u64 seed) {
    // ---- ribbon ----
    {
        typedef MS void (*T)(const void*, void*, const float*, float);
        typedef MS void (*T5)(const void*, void*, const float*, float, i32);
        auto g = [](Rng& r, float* m, Args& x) {
            const int ini = r.n(5);
            poe<i32>(m, 18, ini);
            poe<i32>(m, 19, ini - 2 + r.n(9));
            xform(r, m, 32);
            verts(r, m, 64, 12);
            x.f[0] = fv(r, -0.5f, 1.5f);
            x.a = r.n(4);
        };
        roda("fita_move_vertices", N, seed, g,
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1405d0fb0)(m, m + 64, m + 32, x.f[0]); return 0; },
             [](float* m, const Args& x) -> u64 { fita_move_vertices(m, m + 64, m + 32, x.f[0]); return 0; }, FLOAT);
        roda("fita_move_vertices_zera", N, seed, g,
             [](float* m, const Args& x) -> u64 { ORIG(T5, 0x1405d10f0)(m, m + 64, m + 32, x.f[0], x.a); return 0; },
             [](float* m, const Args& x) -> u64 { fita_move_vertices_zera(m, m + 64, m + 32, x.f[0], x.a); return 0; }, FLOAT);
        roda("fita_move_vertices_anexo", N, seed, g,
             [](float* m, const Args& x) -> u64 { ORIG(T5, 0x1405d1260)(m, m + 64, m + 32, x.f[0], x.a); return 0; },
             [](float* m, const Args& x) -> u64 { fita_move_vertices_anexo(m, m + 64, m + 32, x.f[0], x.a); return 0; }, FLOAT);
    }
    {
        typedef MS void (*T)(const void*, void* const*);
        roda("fita_recalcula_normais", N, seed,
             [](Rng& r, float* m, Args&  x) {
                 const int n = 1 + r.n(10), nf = r.n(9);
                 poe<i32>(m, 0, n);
                 poe<i32>(m, 1, nf);
                 x.ptr(m, 2, 40);
                 poe<i32>(m, 16, r.n(4));
                 x.ptr(m, 20, 110);
                 for (int k = 0; k < nf; k++) {
                     bytes_rand(r, m, 40 + 7 * k, 4);
                     for (int c = 4; c < 7; c++) poe<i32>(m, 40 + 7 * k + c, r.n(n));
                 }
                 verts(r, m, 110, 10);
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1405d1ac0)(m, em<void*>(m, 20)); return 0; },
             [](float* m, const Args&) -> u64 { fita_recalcula_normais(m, em<void*>(m, 20)); return 0; }, FLOAT);
    }
    {
        typedef MS i32 (*T)(void*, void* const*);
        roda("fita_segue_anexos", N, seed,
             [](Rng& r, float* m, Args& x) {
                 m[14] = fv(r, 0, 1);
                 poe<i32>(m, 15, r.n(6) == 0);
                 const int na = r.n(5);
                 poe<i32>(m, 0x270 / 4, na);
                 x.ptr(m, 0x268 / 4, 160);
                 x.ptr(m, 158, 250);
                 for (int k = 0; k < 4; k++) {
                     const int a = 160 + 22 * k;
                     xform(r, m, a);
                     xform(r, m, a + 8);
                     m[a + 16] = r.n(5) == 0 ? 1.0f : fv(r, 0, 1.3f);
                     poe<i32>(m, a + 17, r.n(4) != 0);
                     const int ini = r.n(8);
                     poe<i32>(m, a + 18, ini);
                     poe<i32>(m, a + 19, ini - 1 + r.n(5));
                     poe<i32>(m, a + 21, r.n(2));
                 }
                 verts(r, m, 250, 12);
             },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0x1405d2b80)(m, em<void*>(m, 158))); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(fita_segue_anexos(m, em<void*>(m, 158))); }, FLOAT);
    }

    // ---- color maps / tables ----
    {
        typedef MS void* (*T)(void*);
        auto g = [](Rng& r, float* m, Args& x) { x.usado = 560; bytes_rand(r, m, 0, 560); };
        roda("imagem_dupla_inicia", N / 4, seed, g,
             [](float* m, const Args&) -> u64 { return rel(m, ORIG(T, 0x1405d3390)(m)); },
             [](float* m, const Args&) -> u64 { return rel(m, imagem_dupla_inicia(m)); }, ESTRITO);
        typedef MS void (*T2)(void*);
        roda("tabela_grade_inicia", N / 4, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T2, 0x1405d3830)(m); return 0; },
             [](float* m, const Args&) -> u64 { tabela_grade_inicia(m); return 0; }, ESTRITO);
        roda("tabela_tecla_inicia", N / 4, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T2, 0x1405d5c50)(m); return 0; },
             [](float* m, const Args&) -> u64 { tabela_tecla_inicia(m); return 0; }, ESTRITO);
    }
    {
        auto g = [](Rng& r, float* m, Args& x) {
            for (int k = 0; k < 210; k++)
                poe<u32>(m, k, r.n(4) == 0 ? 0xffffu : r.n(4) == 0 ? 0u : r.n(2) ? r.w() : r.w() & 0xffff);
            x.a = r.n(8) == 0 ? static_cast<i32>(r.w()) : r.n(162) - 3;
        };
        typedef MS u32 (*T)(const void*, i32);
        roda("tabela_grade_le", N, seed, g,
             [](float* m, const Args& x) -> u64 { return ORIG(T, 0x1405d3810)(m, x.a); },
             [](float* m, const Args& x) -> u64 { return tabela_grade_le(m, x.a); }, ESTRITO);
        typedef MS i32 (*T2)(const void*, i32, u32*);
        roda("tabela_grade_posicao", N, seed, g,
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T2, 0x1405d3c20)(m, x.a, em<u32>(m, 300))); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(tabela_grade_posicao(m, x.a, em<u32>(m, 300))); }, ESTRITO);
        roda("tabela_tecla_le", N, seed, g,
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T2, 0x1405d5c20)(m, x.a, em<u32>(m, 300))); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(tabela_tecla_le(m, x.a, em<u32>(m, 300))); }, ESTRITO);
    }
    {
        typedef MS void (*T)(u8*, float, const void*);
        roda("imagem_onda_horizontal", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 0, 270);
                 x.f[0] = r.n(6) == 0 ? static_cast<float>(r.n(22)) / 21.0f - 0.5f : fv(r, -0.2f, 1.3f);
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1405d4f30)(em<u8>(m, 0), x.f[0], m + 266); return 0; },
             [](float* m, const Args& x) -> u64 { imagem_onda_horizontal(em<u8>(m, 0), x.f[0], m + 266); return 0; }, ESTRITO);
    }
    {
        typedef MS void (*T)(const void*, u8*, float, const void*);
        roda("imagem_onda_mapa", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 740;
                 poe<u64>(m, 4, 0);
                 const int nn = r.n(31);
                 const float t = r.n(5) == 0 ? 0.5f : fv(r, -0.2f, 1.2f);
                 x.f[0] = t;
                 for (int k = 0; k < nn; k++) {
                     const int w = 16 + 10 * k;
                     poe<u64>(m, w + 2, 0);
                     poe<u64>(m, w + 4, 0);
                     const int key = r.n(8) == 0 ? 0x9a : r.n(8) == 0 ? r.n(300) - 50 : 1 + r.n(150);
                     poe<i32>(m, w + 6, key);
                     m[w + 7] = r.n(6) == 0 ? 0.5f + (r.n(2) ? t : -t) : fv(r, -0.3f, 1.8f);
                     if (k == 0) { x.ptr(m, 4, w); continue; }
                     for (int no = 16;;) {
                         const int lado = pega<i32>(m, no + 6) < key ? 4 : 2;
                         const u64 f = pega<u64>(m, no + lado);
                         if (f == 0) { x.ptr(m, no + lado, w); break; }
                         no = static_cast<int>(f / 4);
                     }
                 }
                 bytes_rand(r, m, 400, 312);
                 bytes_rand(r, m, 723, 1);
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1405d63e0)(m, em<u8>(m, 400), x.f[0], m + 720); return 0; },
             [](float* m, const Args& x) -> u64 { imagem_onda_mapa(m, em<u8>(m, 400), x.f[0], m + 720); return 0; }, ESTRITO);
    }
    {
        typedef MS u64 (*T)(i32);
        roda("evento_indice", N, seed,
             [](Rng& r, float*, Args& x) {  // only existing codes: the original does not terminate on the others
                 x.a = pega<i32>(static_cast<const float*>(ar.at(0x14106c8c4)), 6 * r.n(135));
             },
             [](float*, const Args& x) -> u64 { return (ORIG(T, 0x1405dad10)(x.a) - 0x14106c8c0ull) / 0x18; },
             [](float*, const Args& x) -> u64 { return static_cast<u64>(static_cast<i64>(evento_indice(x.a))); }, ESTRITO);
    }
    {
        typedef MS void (*T)(void*, const void*, const void*);
        roda("pano_descreve_buffers", N / 4, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 100 + 0x5c4c / 4;
                 bytes_rand(r, m, 0, 100);
                 for (int o : {0x14, 0xc, 0x4ca4, 0x4cac, 0x5c48}) poe<u32>(m, 100 + o / 4, r.w());
                 for (int o : {6, 8, 10, 12}) x.ptr(m, o, 0);
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1405d66a0)(m, m + 100, m + 20); return 0; },
             [](float* m, const Args&) -> u64 { pano_descreve_buffers(m, m + 100, m + 20); return 0; }, ESTRITO);
    }

    // ---- defaults ----
    t_padrao("padrao_ambient_sound_group", N, seed, 0x1405d0d10, padrao_ambient_sound_group);
    t_padrao("padrao_explosion_group", N, seed, 0x1405d0e10, padrao_explosion_group);
    t_padrao("padrao_cloth_group", N, seed, 0x1405d32d0, padrao_cloth_group);
    t_padrao("padrao_animation2d_group", N, seed, 0x1405d9660, padrao_animation2d_group);

    // ---- keys / hash ----
    {
        typedef MS u8 (*T)(const void*, const void*);
        auto g = [](Rng& r, float* m, Args&) {
            bytes_rand(r, m, 0, 4);
            std::memcpy(m + 8, m, 16);
            if (r.n(3)) poe<u32>(m, 8 + r.n(4), r.w());
        };
        roda("id96_igual", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1406e81e0)(m, m + 8); },
             [](float* m, const Args&) -> u64 { return id96_igual(m, m + 8); }, ESTRITO);
        roda("id128_igual", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1406e81b0)(m, m + 8); },
             [](float* m, const Args&) -> u64 { return id128_igual(m, m + 8); }, ESTRITO);
        auto g2 = [](Rng& r, float* m, Args& x) {
            x.usado = 640;
            textos(r, m);
            chave(r, m, x, 0);
            chave(r, m, x, 20);
        };
        typedef MS i32 (*T2)(const void*, const void*);
        roda("texto_rep_igual", N, seed, g2,
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T2, 0x14017dc50)(m + 10, m + 30)); },
             [](float* m, const Args&) -> u64 { return texto_rep_igual(m + 10, m + 30); }, ESTRITO);
        roda("chave_variante_igual", N, seed, g2,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x140525e20)(m, m + 20); },
             [](float* m, const Args&) -> u64 { return chave_variante_igual(m, m + 20); }, ESTRITO);
    }
    auto procura = [=](const char* nome, u64 va, auto nossa, int desloc) {
        typedef MS void* (*T)(void*, void*, const void*, const void*);
        // out 0, it 8, end 16, key 20, buckets 40 (up to 8), nodes 60 + 24*k (up to 12)
        roda(nome, N, seed,
             [=](Rng& r, float* m, Args& x) {
                 x.usado = 640;
                 textos(r, m);
                 chave(r, m, x, 20);
                 const int nb = 1 + r.n(6), n = r.n(12);
                 int cauda[6];
                 for (int b = 0; b < nb; b++) { poe<u64>(m, 40 + 2 * b, 0); cauda[b] = 40 + 2 * b; }
                 for (int k = 0; k < n; k++) {
                     const int no = 60 + 24 * k, b = r.n(nb);
                     poe<u64>(m, no, 0);
                     chave(r, m, x, no + desloc);
                     x.ptr(m, cauda[b], no);
                     cauda[b] = no;
                 }
                 int b0 = 0;
                 while (b0 < nb && pega<u64>(m, 40 + 2 * b0) == 0) b0++;
                 if (b0 < nb) x.ptr(m, 8, static_cast<int>(pega<u64>(m, 40 + 2 * b0) / 4));
                 else poe<u64>(m, 8, 0);
                 x.ptr(m, 10, 40 + 2 * b0);
                 x.ptr(m, 12, 40 + 2 * nb);
                 for (int w : {0, 2, 4}) x.ptr(m, w, 0);
                 if (n && r.n(3) == 0) x.ptr(m, 16, 60 + 24 * r.n(n));
                 else poe<u64>(m, 16, 0);
             },
             [=](float* m, const Args&) -> u64 { return rel(m, ORIG(T, va)(m, m + 8, m + 16, m + 20)); },
             [=](float* m, const Args&) -> u64 { return rel(m, nossa(m, m + 8, m + 16, m + 20)); }, ESTRITO);
    };
    procura("hash_procura_de_20", 0x1405df3f0, hash_procura_de_20, 8);
    procura("hash_procura_de_08", 0x1405df4b0, hash_procura_de_08, 2);
    {
        typedef MS u8 (*T)(const void*, u64);
        roda("mapa_u64_contem", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int nb = 1 << r.n(4), n = r.n(12);
                 poe<u64>(m, 2, static_cast<u64>(nb));
                 if (r.n(20)) x.ptr(m, 4, 40); else poe<u64>(m, 4, 0);
                 int cauda[8];
                 for (int b = 0; b < nb; b++) { poe<u64>(m, 40 + 2 * b, 0); cauda[b] = 40 + 2 * b; }
                 for (int k = 0; k < n; k++) {
                     const u64 c = r.n(3) ? static_cast<u64>(r.n(64)) : r.g();
                     u64 h = (c ^ c >> 33) * 0xff51afd7ed558ccdull;
                     h = (h ^ h >> 33) * 0xc4ceb9fe1a85ec53ull;
                     h ^= h >> 33;
                     const int b = static_cast<int>(h & static_cast<u64>(nb - 1));
                     x.ptr(m, cauda[b], 80 + 4 * k);
                     cauda[b] = 80 + 4 * k;
                     poe<u64>(m, 80 + 4 * k, 0);
                     poe<u64>(m, 82 + 4 * k, c);
                     if (r.n(n) == 0) x.i = static_cast<i64>(c);
                 }
                 if (r.n(3) == 0) x.i = r.n(2) ? r.n(64) : static_cast<i64>(r.g());
             },
             [](float* m, const Args& x) -> u64 { return ORIG(T, 0x1405dcaa0)(m, static_cast<u64>(x.i)); },
             [](float* m, const Args& x) -> u64 { return mapa_u64_contem(m, static_cast<u64>(x.i)); }, ESTRITO);
        typedef MS i32 (*T2)(void*, i32);
        roda("evento_rolagem_aceito", N, seed,
             [](Rng& r, float*, Args& x) { x.a = r.n(8) == 0 ? static_cast<i32>(r.w()) : r.n(64) - 2; },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T2, 0x1405d89a0)(m, x.a)); },
             [](float*, const Args& x) -> u64 { return evento_rolagem_aceito(x.a); }, ESTRITO);
    }
}

}  // namespace

int main(int argc, char** argv) { return principal(argc, argv, testes); }
