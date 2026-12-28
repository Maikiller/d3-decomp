// PURE-CORE batch 1: differential of the pano_a leaves against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Criterion: see core_harness.hpp.
// Usage: pano_a_runner <exe> [N] [--seed S] [--so nome] [--jobs J]
#include "d3priv/pano_a.hpp"

#include "core_harness.hpp"
#include "core_pool_gen.hpp"

namespace {

using namespace d3priv;

// u64 at [16, 16 + 2*n); keys with many repetitions in part of the cases
void gera_u64(Rng& r, float* m, Args& x, int nmin, int nmax) {
    x.a = nmin + r.n(nmax - nmin + 1);
    const int faixa = r.n(4);
    const int ordem = r.n(8);
    for (int k = 0; k < x.a; k++) {
        u64 v = faixa == 0 ? r.g() : faixa == 1 ? static_cast<u64>(r.n(4)) : static_cast<u64>(r.n(1000));
        if (ordem == 0) v = static_cast<u64>(k);
        if (ordem == 1) v = static_cast<u64>(x.a - k);
        poe<u64>(m, 16 + 2 * k, v);
    }
    x.usado = 16 + 2 * x.a + 8;
}
void gera_curva(Rng& r, float* m, Args& x, int cab, int nos) {
    const int n = r.n(9);
    poe<i32>(m, cab, r.n(20) == 0 ? -1 : n);
    x.ptr(m, cab + 8, nos);
    vec(r, m, nos, 27, 100.0f);
}
void gera_caixa(Rng& r, float* m, int w) {  // min and max at +0xf8 and +0x104
    for (int k = 0; k < 3; k++) {
        m[w + 62 + k] = fv(r, -20, 5);
        m[w + 65 + k] = m[w + 62 + k] + fv(r, 0, 20);
    }
}

void testes(long N, u64 seed) {
    // ---- pool ----
    {
        typedef MS void* (*T)(const void*, u32);
        roda("pool_blocos_elemento", N, seed,
             [](Rng& r, float* m, Args& x) { gera_pool(r, m, x, 90, true, 8); },
             [](float* m, const Args& x) -> u64 { return rel(m, ORIG(T, 0x1401d14d0)(m, 0xabc0000u | static_cast<u32>(x.b))); },
             [](float* m, const Args& x) -> u64 { return rel(m, pool_blocos_elemento(m, static_cast<std::uint16_t>(x.b))); },
             ESTRITO);
    }
    t_busca("pool_blocos_busca", N, seed, 0x1401d1510, pool_blocos_busca, 90, true, 8);
    t_zera("pool_blocos_zera", N, seed, 0x1404d25c0, pool_blocos_zera, 90, true, 8);
    t_libera("pool_blocos_libera", N, seed, 0x1404d2660, pool_blocos_libera, 90, true, 8);
    t_libera_id("pool_blocos_libera_id", N, seed, 0x1404d2700, pool_blocos_libera_id, 90, true, 8);
    t_proximo("pool_blocos_proximo", N, seed, 0x1404d2800, pool_blocos_proximo, 90, true, 8);
    t_zera("pool_2b18_zera", N, seed, 0x1404d6290, pool_2b18_zera, 0x2b18 / 4, false, 4);
    t_busca("pool_2b18_busca", N, seed, 0x1404d6500, pool_2b18_busca, 0x2b18 / 4, false, 4);
    t_proximo("pool_2b18_proximo", N, seed, 0x1404d6530, pool_2b18_proximo, 0x2b18 / 4, false, 4);
    t_zera("pool_94_zera", N, seed, 0x1404dad10, pool_94_zera, 0x94 / 4, false, 12);
    t_libera("pool_94_libera", N, seed, 0x1404dada0, pool_94_libera, 0x94 / 4, false, 12);
    t_libera_id("pool_94_libera_id", N, seed, 0x1404dae10, pool_94_libera_id, 0x94 / 4, false, 12);
    t_busca("pool_94_busca", N, seed, 0x1404daf20, pool_94_busca, 0x94 / 4, false, 12);
    t_proximo("pool_94_proximo", N, seed, 0x1404daf50, pool_94_proximo, 0x94 / 4, false, 12);
    t_zera("pool_27c_zera", N, seed, 0x1404e6840, pool_27c_zera, 0x27c / 4, false, 8);
    t_libera("pool_27c_libera", N, seed, 0x1404e6a70, pool_27c_libera, 0x27c / 4, false, 8);

    // ---- sorting ----
    {
        typedef MS void (*T)(u64*, u64*, i64, u8);
        roda("ordena_u64", N, seed,
             [](Rng& r, float* m, Args& x) {
                 gera_u64(r, m, x, 0, r.n(3) == 0 ? 400 : 80);
                 x.i = r.n(3) == 0 ? r.n(4) : x.a;  // low limit falls into heapsort
             },
             [](float* m, const Args& x) -> u64 {
                 ORIG(T, 0x1404dc520)(em<u64>(m, 16), em<u64>(m, 16) + x.a, x.i, 0); return 0; },
             [](float* m, const Args& x) -> u64 {
                 ordena_u64(em<u64>(m, 16), em<u64>(m, 16) + x.a, x.i); return 0; }, ESTRITO);
    }
    auto faixa_u64 = [=](const char* nome, u64 va, void (*nossa)(u64*, u64*), int nmin) {
        typedef MS void (*T)(u64*, u64*, u8);
        roda(nome, N, seed, [=](Rng& r, float* m, Args& x) { gera_u64(r, m, x, nmin, 50); },
             [=](float* m, const Args& x) -> u64 { ORIG(T, va)(em<u64>(m, 16), em<u64>(m, 16) + x.a, 0); return 0; },
             [=](float* m, const Args& x) -> u64 { nossa(em<u64>(m, 16), em<u64>(m, 16) + x.a); return 0; }, ESTRITO);
    };
    faixa_u64("ordena_u64_insercao", 0x1404dc710, [](u64* a, u64* b) { ordena_u64_insercao(a, b); }, 1);
    faixa_u64("ordena_u64_heap", 0x1404dc920, [](u64* a, u64* b) { ordena_u64_heap(a, b); }, 0);
    faixa_u64("heap_cria_u64", 0x1404dc960, [](u64* a, u64* b) { heap_cria_u64(a, b); }, 0);
    faixa_u64("heap_ordena_u64", 0x1404dca00, [](u64* a, u64* b) { heap_ordena_u64(a, b); }, 0);
    {
        typedef MS u64* (*T)(u64*, u64*, u64*, u8);
        roda("mediana3_u64", N, seed,
             [](Rng& r, float* m, Args& x) { gera_u64(r, m, x, 3, 6); },
             [](float* m, const Args&) -> u64 { u64* v = em<u64>(m, 16); return rel(m, ORIG(T, 0x1404dc760)(v, v + 1, v + 2, 0)); },
             [](float* m, const Args&) -> u64 { u64* v = em<u64>(m, 16); return rel(m, mediana3_u64(v, v + 1, v + 2)); },
             ESTRITO);
        typedef MS u64* (*T9)(u64*, u64*, u8);
        roda("mediana9_u64", N, seed,
             [](Rng& r, float* m, Args& x) { gera_u64(r, m, x, 1, 120); },
             [](float* m, const Args& x) -> u64 { u64* v = em<u64>(m, 16); return rel(m, ORIG(T9, 0x1404dc790)(v, v + x.a, 0)); },
             [](float* m, const Args& x) -> u64 { u64* v = em<u64>(m, 16); return rel(m, mediana9_u64(v, v + x.a)); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(u64*, i64, i64, const u64*, u8);
        auto g = [](Rng& r, float* m, Args& x) {
            gera_u64(r, m, x, 1, 50);
            poe<u64>(m, 0, r.n(2) ? static_cast<u64>(r.n(1000)) : r.g());
            x.b = r.n(x.a);                      // hole
            x.c = r.n(2) ? 0 : r.n(x.b + 1);     // top
        };
        roda("heap_sobe_u64", N, seed, g,
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1404dc860)(em<u64>(m, 16), x.c, x.b, em<u64>(m, 0), 0); return 0; },
             [](float* m, const Args& x) -> u64 { heap_sobe_u64(em<u64>(m, 16), x.c, x.b, em<u64>(m, 0)); return 0; }, ESTRITO);
        roda("heap_ajusta_u64", N, seed, g,
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1404dc8a0)(em<u64>(m, 16), x.b, x.a, em<u64>(m, 0), 0); return 0; },
             [](float* m, const Args& x) -> u64 { heap_ajusta_u64(em<u64>(m, 16), x.b, x.a, em<u64>(m, 0)); return 0; }, ESTRITO);
    }

    // ---- animation / particle ----
    {
        typedef MS void (*T)(void*);
        auto g = [](Rng& r, float* m, Args&) { bytes_rand(r, m, 0, 16); };
        roda("anim_mistura_inicia", N, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T, 0x14057d4c0)(m); return 0; },
             [](float* m, const Args&) -> u64 { anim_mistura_inicia(m); return 0; }, ESTRITO);
        roda("anim_quadro_inicia", N, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T, 0x14057f8b0)(m); return 0; },
             [](float* m, const Args&) -> u64 { anim_quadro_inicia(m); return 0; }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(void*, void*, float);
        roda("anim_controle_avanca", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 7, 2.0f);
                 if (r.n(2)) { m[0] = std::fabs(m[0]); m[1] = m[0] + std::fabs(m[1]); }
                 if (r.n(2)) { m[4] = std::fabs(m[4]); m[6] = m[4] + std::fabs(m[6]); }
                 poe<u32>(m, 2, static_cast<u32>(r.n(2) * r.n(9)));
                 poe<u32>(m, 3, static_cast<u32>(r.n(2) * r.n(9)));
                 x.f[0] = fv(r, r.n(4) ? 0.0f : -1.0f, 1.0f);
             },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0x1404d0970)(m, m + 32, x.f[0])); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(anim_controle_avanca(m, m + 32, x.f[0])); }, FLOAT);
    }
    {
        typedef MS void (*T)(const void*, float*, float*);
        roda("curva_min_max", N, seed,
             [](Rng& r, float* m, Args& x) { gera_curva(r, m, x, 0, 40); },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x14057f3e0)(m, m + 100, m + 101); return 0; },
             [](float* m, const Args&) -> u64 { curva_min_max(m, m + 100, m + 101); return 0; }, FLOAT);
    }
    auto g_emissor = [](Rng& r, float* m, Args& x) {
        poe<u32>(m, 3, r.w());
        poe<u32>(m, 5, r.n(2) ? 0u : r.w());
        gera_curva(r, m, x, 0xf0 / 4, 300);
        gera_curva(r, m, x, 0x360 / 4, 340);
    };
    {
        typedef MS float (*T)(const void*);
        roda("emissor_vida_maxima", N, seed, g_emissor,
             [](float* m, const Args&) -> u64 { return cru(ORIG(T, 0x1404d4640)(m)); },
             [](float* m, const Args&) -> u64 { return cru(emissor_vida_maxima(m)); }, ESTRITO, RF);
        typedef MS i32 (*T2)(const void*);
        roda("emissor_tem_segunda_curva", N, seed, g_emissor,
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T2, 0x1404d4b80)(m)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(emissor_tem_segunda_curva(m)); }, ESTRITO);
    }
    {
        typedef MS u64 (*T)(i32*, void*, u32*);
        roda("fila_retira_melhor", N, seed,
             [](Rng& r, float* m, Args&) {
                 const int n = 1 + r.n(12);
                 poe<i32>(m, 0, n);
                 bytes_rand(r, m, 16, 6 * n);
                 const int faixa = 1 + r.n(4);
                 for (int k = 0; k < n; k++) {
                     if (r.n(8)) poe<i32>(m, 16 + 6 * k + 3, r.n(faixa) - 1);
                     m[16 + 6 * k + 4] = r.n(3) ? fv(r, -5, 5) : static_cast<float>(r.n(3));
                 }
             },
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1404d3f50)(em<i32>(m, 0), m + 16, em<u32>(m, 4)); },
             [](float* m, const Args&) -> u64 { return fila_retira_melhor(em<i32>(m, 0), m + 16, em<u32>(m, 4)); }, ESTRITO);
    }
    {
        typedef MS float (*T)(void*, const void*);
        roda("pano_resolve_capsulas", N, seed,
             [](Rng& r, float* m, Args&) {
                 vec(r, m, 0, 5, 3.0f);
                 const int n = r.n(6);
                 for (int k = 0; k < n; k++) {
                     const int c = 16 + 4 + 7 * k;
                     vec(r, m, c, 6, 3.0f);
                     if (r.n(6) == 0) std::memcpy(m + c + 3, m + c, 12);
                     m[c + 6] = fv(r, 0, 4);
                 }
                 poe<i32>(m, 16 + 0x390 / 4, r.n(30) == 0 ? -1 : n);
             },
             [](float* m, const Args&) -> u64 { return cru(ORIG(T, 0x1404d5370)(m, m + 16)); },
             [](float* m, const Args&) -> u64 { return cru(pano_resolve_capsulas(m, m + 16)); }, FLOAT, RF);
    }
    {
        typedef MS i32 (*T)(const void*);
        roda("ator_valor_se_tipo_0_ou_5", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 0x2a30 / 4 + 4;
                 poe<i32>(m, 0x2a30 / 4, r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(8) - 1);
                 poe<u32>(m, 0x2a34 / 4, r.w());
             },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0x1404d8810)(m)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ator_valor_se_tipo_0_ou_5(m)); }, ESTRITO);
        typedef MS u8 (*T2)(i32);
        roda("tipo_0_ou_5", N, seed,
             [](Rng& r, float*, Args& x) { x.a = r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(8) - 1; },
             [](float*, const Args& x) -> u64 { return ORIG(T2, 0x1403c60a0)(x.a); },
             [](float*, const Args& x) -> u64 { return tipo_0_ou_5(x.a); }, ESTRITO);
    }

    // ---- memory / screen geometry ----
    {
        typedef MS void* (*T)(const void*, const void*, void*);
        roda("copia_faixa_128", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 900;
                 bytes_rand(r, m, 0, 900);
                 x.a = r.n(5);
                 x.b = r.n(4) == 0 ? r.n(74) : 0;       // non-multiple remainder
                 x.c = r.n(3) == 0 ? r.n(150) : 450;    // destination (may overlap)
             },
             [](float* m, const Args& x) -> u64 { return rel(m, ORIG(T, 0x1404e62f0)(m, m + 74 * x.a + x.b, m + x.c)); },
             [](float* m, const Args& x) -> u64 { return rel(m, copia_faixa_128(m, m + 74 * x.a + x.b, m + x.c)); }, ESTRITO);
        roda("copia_faixa_1c", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 0, 200);
                 x.a = r.n(10);
                 x.b = r.n(3) == 0 ? r.n(200) : 200;
             },
             [](float* m, const Args& x) -> u64 { return rel(m, ORIG(T, 0x1404e7750)(m + 70, m + 70 + 7 * x.a, m + x.b)); },
             [](float* m, const Args& x) -> u64 { return rel(m, copia_faixa_1c(m + 70, m + 70 + 7 * x.a, m + x.b)); }, ESTRITO);
        typedef MS void* (*T2)(void*, const void*);
        roda("copia_9c", N, seed,
             [](Rng& r, float* m, Args&) { bytes_rand(r, m, 0, 100); },
             [](float* m, const Args&) -> u64 { return rel(m, ORIG(T2, 0x1404fcea0)(m + 50, m)); },
             [](float* m, const Args&) -> u64 { return rel(m, copia_9c(m + 50, m)); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(void*, const float*, float, const u8*);
        roda("tri_buffer_adiciona", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe<i32>(m, 0, r.n(6) == 0 ? 0xfe + r.n(4) : r.n(16));
                 x.usado = 32 + 12 * 256 + 8;
                 x.ptr(m, 2, 32);
                 vec(r, m, 8, 6, 2000.0f);
                 poe<u32>(m, 20, r.w());
                 x.f[0] = fv(r, -1, 1);
             },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0x1404e77e0)(m, m + 8, x.f[0], em<u8>(m, 20))); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(tri_buffer_adiciona(m, m + 8, x.f[0], em<u8>(m, 20))); }, ESTRITO);
        typedef MS i32 (*T2)(const void*, i32, float*);
        roda("tri_buffer_le", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int n = r.n(9);
                 poe<i32>(m, 0, n);
                 x.usado = 32 + 12 * 24 + 4;
                 x.ptr(m, 2, 32);
                 bytes_rand(r, m, 32, 12 * 24);
                 x.a = r.n(20) == 0 ? static_cast<i32>(r.w() | 0x80000000u) : r.n(3 * n + 3) - 1;
             },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T2, 0x1404e79d0)(m, x.a, m + 8)); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(tri_buffer_le(m, x.a, m + 8)); }, ESTRITO);
    }

    // ---- model instance ----
    {
        typedef MS void (*T)(void*, const void*, const float*);
        roda("instancia_testa_frustum", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe<u32>(m, 0x250 / 4, r.n(8) == 0 ? r.w() : r.w() | 1u);
                 m[0xbc / 4] = fv(r, 0, 3);
                 vec(r, m, 0x128 / 4, 12, 1.0f);
                 vec(r, m, 0x158 / 4, 3, 20.0f);
                 vec(r, m, 200 + 0xc8 / 4, 4, 10.0f);
                 gera_caixa(r, m, 260);
                 if (r.n(3)) x.ptr(m, 0x1c8 / 4, 260);
                 else poe<u64>(m, 0x1c8 / 4, 0);
                 for (int k = 0; k < 6; k++) {
                     vec(r, m, 340 + 4 * k, 3, 1.0f);
                     m[343 + 4 * k] = fv(r, -30, 5);
                 }
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1404ec940)(m, m + 200, m + 340); return 0; },
             [](float* m, const Args&) -> u64 { instancia_testa_frustum(m, m + 200, m + 340); return 0; }, ESTRITO);
    }
    {
        typedef MS void (*T)(void*, const void*, const void*, u64, const void*, const void*, const float*,
                             i32, const void*, u32, u64);
        // out 0..128 (0x1b8), a 128 (0x1e4), mat 256 (0x2f0), s 450, geo 480 (0x190), world 600, bones 620
        roda("instancia_prepara_desenho", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 680;
                 bytes_rand(r, m, 0, 680);
                 if (r.n(2)) poe<u32>(m, 450 + 0x38 / 4, ~0u);
                 if (r.n(2)) poe<u32>(m, 256 + 0x2e4 / 4, ~0u);
                 if (r.n(2)) poe<u32>(m, 480, r.w() & ~0xa000u);
                 if (r.n(2)) poe<u32>(m, 256 + 0x1f8 / 4, static_cast<u32>(r.n(3)));
                 vec(r, m, 256 + 0x214 / 4, 5, 3.0f);
                 vec(r, m, 256 + 0x22c / 4, 5, 3.0f);
                 if (r.n(5) == 0) m[256 + 0x22c / 4] = r.n(2) ? 0.0f : -0.0f;
                 x.ptr(m, 480 + 0x188 / 4, 40);
                 for (int o : {0x160, 0x188, 0x190, 0x198, 0x1b0}) x.ptr(m, o / 4, 10);
                 x.a = r.n(4) == 0 ? 0 : r.n(17);
                 x.b = static_cast<i32>(r.w());
                 x.i = static_cast<i64>(r.g());
             },
             [](float* m, const Args& x) -> u64 {
                 ORIG(T, 0x1404ef190)(m, m + 128, m + 256, 0xdeadull, m + 450, m + 480, m + 600, x.a, m + 620,
                                      static_cast<u32>(x.b), static_cast<u64>(x.i)); return 0; },
             [](float* m, const Args& x) -> u64 {
                 instancia_prepara_desenho(m, m + 128, m + 256, m + 450, m + 480, m + 600, x.a, m + 620,
                                           static_cast<u32>(x.b), static_cast<u64>(x.i)); return 0; }, FLOAT);
    }
    {
        typedef MS void (*T)(const void*, const void*, float*);
        roda("instancia_transform_anexo", N, seed,
             [](Rng& r, float* m, Args&) {
                 quat(r, m, 0xf0 / 4); vec(r, m, 0x100 / 4, 4, 50.0f);
                 quat(r, m, 100 + 0x44 / 4); vec(r, m, 100 + 0x54 / 4, 4, 50.0f);
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1404f09a0)(m, m + 100, m + 200); return 0; },
             [](float* m, const Args&) -> u64 { instancia_transform_anexo(m, m + 100, m + 200); return 0; }, FLOAT);
    }
    {
        typedef MS u32 (*T)(const void*, i32);
        roda("tabela_valor", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 60, 60);
                 const int n = r.n(20);
                 if (r.n(10)) x.ptr(m, 6, 20); else poe<u64>(m, 6, 0);
                 x.ptr(m, 20 + 18, 80);
                 poe<i32>(m, 20 + 20, n);
                 x.a = r.n(30) - 5;  // negative reads before the table, like the original
             },
             [](float* m, const Args& x) -> u64 { return ORIG(T, 0x1404f17a0)(m, x.a); },
             [](float* m, const Args& x) -> u64 { return tabela_valor(m, x.a); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const void*, u64);
        // buckets 40.., nodes 80.. {next, key}. The chaining uses the right hash (our test
        // function) in part of the nodes and any bucket in the others.
        roda("conjunto_u64_contem", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int nb = 1 << r.n(4), n = r.n(12);
                 poe<u64>(m, 0x58 / 4, static_cast<u64>(nb));
                 if (r.n(20)) x.ptr(m, 0x60 / 4, 40); else poe<u64>(m, 0x60 / 4, 0);
                 for (int b = 0; b < nb; b++) poe<u64>(m, 40 + 2 * b, 0);
                 int cauda[8];
                 for (int b = 0; b < nb; b++) cauda[b] = 40 + 2 * b;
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
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0x1404f1c50)(m, static_cast<u64>(x.i))); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(conjunto_u64_contem(m, static_cast<u64>(x.i))); }, ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        roda("instancia_atualiza_esfera", N, seed,
             [](Rng& r, float* m, Args& x) {
                 quat(r, m, 0xa0 / 4);
                 vec(r, m, 0xb0 / 4, 3, 50.0f);
                 m[0xbc / 4] = fv(r, 0, 3);
                 x.ptr(m, 0x1c8 / 4, 130);
                 gera_caixa(r, m, 130);
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1404f2cc0)(m); return 0; },
             [](float* m, const Args&) -> u64 { instancia_atualiza_esfera(m); return 0; }, FLOAT);
        typedef MS float* (*T2)(float*, const void*);
        roda("transform_inverso_de", N, seed,
             [](Rng& r, float* m, Args&) {
                 quat(r, m, 20 + 0x108 / 4);
                 vec(r, m, 20 + 0x118 / 4, 3, 50.0f);
                 m[20 + 0x124 / 4] = fv(r, 0.1f, 3);
             },
             [](float* m, const Args&) -> u64 { return rel(m, ORIG(T2, 0x1404f2ee0)(m, m + 20)); },
             [](float* m, const Args&) -> u64 { return rel(m, transform_inverso_de(m, m + 20)); }, FLOAT);
    }
    {
        typedef MS i32 (*T)(const void*, u32);
        auto g = [](Rng& r, float* m, Args& x) {
            poe<u32>(m, 0x250 / 4, r.n(6) == 0 ? r.w() : (r.w() & ~3u) | 1u);
            poe<u32>(m, 0x178 / 4, r.n(2) ? ~0u : r.w());
            poe<u32>(m, 0x244 / 4, r.w());
            x.a = static_cast<i32>(r.w());
        };
        roda("instancia_oculta", N, seed, g,
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0x1404f37d0)(m, static_cast<u32>(x.a))); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(instancia_oculta(m, static_cast<u32>(x.a))); }, ESTRITO);
        typedef MS i32 (*T2)(const void*);
        roda("instancia_tem_material", N, seed, g,
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T2, 0x1404aea30)(m)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(instancia_tem_material(m)); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const void*, const void*);
        roda("camera_estado_igual", N, seed,
             [](Rng& r, float* m, Args&) {
                 vec(r, m, 0, 21, 5.0f);
                 poe<u32>(m, 15, static_cast<u32>(r.n(4)));
                 poe<u32>(m, 16, r.n(4) ? static_cast<u32>(r.n(5)) : r.w());
                 std::memcpy(m + 30, m, 84);
                 static const u32 passo[] = {0, 1, 2, ~0u, ~1u, 0x80000000u, 0x80000001u, 0x7fffffffu};
                 poe<u32>(m, 46, pega<u32>(m, 16) + passo[r.n(8)]);
                 if (r.n(2)) {  // one different word
                     const int k = r.n(21);
                     if (r.n(3) == 0) poe<u32>(m, 30 + k, 0x7fc00000u);
                     else poe<u32>(m, 30 + k, pega<u32>(m, 30 + k) + 1);
                 }
             },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0x1404f8720)(m, m + 30)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(camera_estado_igual(m, m + 30)); }, ESTRITO);
        typedef MS void (*T2)(void*, const void*, const void*, float);
        roda("camera_estado_interpola", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 40, 80, 50.0f);
                 quat(r, m, 40); quat(r, m, 80);
                 x.f[0] = fv(r, -0.1f, 1.1f);
             },
             [](float* m, const Args& x) -> u64 { ORIG(T2, 0x1404f8830)(m, m + 40, m + 80, x.f[0]); return 0; },
             [](float* m, const Args& x) -> u64 { camera_estado_interpola(m, m + 40, m + 80, x.f[0]); return 0; }, FLOAT);
    }
    {
        typedef MS void* (*T)(void*);
        roda("arvore_inicia", N, seed,
             [](Rng& r, float* m, Args& x) { bytes_rand(r, m, 0, 40); x.ptr(m, 8, 0); },
             [](float* m, const Args&) -> u64 { return rel(m, ORIG(T, 0x1404fe590)(m)); },
             [](float* m, const Args&) -> u64 { return rel(m, arvore_inicia(m)); }, ESTRITO);
        typedef MS i32 (*T2)(void*, i32);
        roda("evento_ui_aceito", N, seed,
             [](Rng& r, float*, Args& x) { x.a = r.n(8) == 0 ? static_cast<i32>(r.w()) : r.n(64) - 2; },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T2, 0x1404ff360)(m, x.a)); },
             [](float*, const Args& x) -> u64 { return static_cast<u32>(evento_ui_aceito(x.a)); }, ESTRITO);
    }
}

}  // namespace

int main(int argc, char** argv) { return principal(argc, argv, testes); }
