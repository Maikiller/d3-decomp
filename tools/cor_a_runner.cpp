// PURE-CORE batch 3: differential of the cor_a leaves against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Criterion: see core_harness.hpp.
// Usage: cor_a_runner <exe> [N] [--seed S] [--so nome] [--jobs J]
#include "d3priv/cor_a.hpp"

#include "core_harness.hpp"

namespace {

using namespace d3priv;

u64 hash_texto(const char* s) {
    u64 h = 1469598103934665603ull;
    for (; *s; s++) h = (h ^ static_cast<u8>(*s)) * 1099511628211ull;
    return h;
}
void curva(Rng& r, float* m, Args& x, int cab, int nos) {
    poe<i32>(m, cab, r.n(6));
    x.ptr(m, cab + 8, nos);
    vec(r, m, nos, 15, 50.0f);
}

void testes(long N, u64 seed) {
    {
        typedef MS void (*T)(void*, const void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 700 + 330;
            poe<u32>(m, 0xa60 / 4, static_cast<u32>(r.n(2)));
            vec(r, m, 0xa70 / 4, 5, 10.0f);
            vec(r, m, 700 + 0x4fc / 4, 4, 10.0f);
            if (r.n(2)) { m[700 + 0x4fc / 4] = m[0xa70 / 4]; m[700 + 0x500 / 4] = m[0xa74 / 4]; }
            if (r.n(4) == 0) m[700 + 0x500 / 4] = m[0xa74 / 4] + 1e-6f * static_cast<float>(r.n(3));
        };
        CASO("extensao_acumula", N, g, FLOAT, INT, (ORIG(T, 0x14051abe0)(m, m + 700), 0), (extensao_acumula(m, m + 700), 0));
    }
    {
        typedef MS u8* (*T)(const void*, u8*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 0xc88 / 4 + 10;
            poe<double>(m, 0xc70 / 4, r.unid(-1, 7));
            poe<double>(m, 0xc78 / 4, r.n(6) == 0 ? r.n(2) : r.unid(0, 1));
            poe<double>(m, 0xc80 / 4, r.n(6) == 0 ? r.n(2) : r.unid(0, 1));
        };
        CASO("seletor_cor_rgb", N, g, ESTRITO, INT, rel(m, ORIG(T, 0x14051c6c0)(m, em<u8>(m, 2))), rel(m, seletor_cor_rgb(m, em<u8>(m, 2))));
    }
    {
        typedef MS void (*T)(u32*, u32, u32, u32, const u32*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.a = r.n(8); x.b = r.n(8); x.c = x.a + (r.n(3) ? r.n(8) : 0);
            bytes_rand(r, m, 300, 64);
        };
        CASO("imagem_copia_com_passo", N, g, ESTRITO, INT,
             (ORIG(T, 0x14051cca0)(em<u32>(m, 0), static_cast<u32>(x.a), static_cast<u32>(x.b), static_cast<u32>(x.c), em<u32>(m, 300)), 0),
             (imagem_copia_com_passo(em<u32>(m, 0), static_cast<u32>(x.a), static_cast<u32>(x.b), static_cast<u32>(x.c), em<u32>(m, 300)), 0));
    }
    {
        typedef MS void (*T)(const void*, u32*, float*);
        auto g = [](Rng& r, float* m, Args&) {
            poe<i32>(m, 3, r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(11) - 1);
            estado_rng(r, m, 8);
        };
        CASO("curva_amostra_vec3", N, g, FLOAT, INT, (ORIG(T, 0x14057dd30)(m, em<u32>(m, 8), m + 20), 0),
             (curva_amostra_vec3(m, em<u32>(m, 8), m + 20), 0));
    }
    {
        typedef MS float (*T)(const void*);
        typedef MS void (*T2)(void*, void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 680;
            poe<u32>(m, 2, r.w());
            poe<i32>(m, 3, r.n(7) - 1);
            poe<i32>(m, 0x3d0 / 4, r.n(13));
            m[0x8dc / 4] = fv(r, 0, 3000);
            int k = 0;
            for (int o : {0x30, 0xf0, 0x340, 0x370, 0x4e8}) curva(r, m, x, o / 4, 590 + 15 * k++);
        };
        CASO("particula_vida_maxima", N, g, FLOAT, RF, cru(ORIG(T, 0x14058cd70)(m)), cru(particula_vida_maxima(m)));
        CASO("particula_duracao", N, g, FLOAT, RF, cru(ORIG(T, 0x14058cdf0)(m)), cru(particula_duracao(m)));
        CASO("particula_ajusta_duracao", N, g, FLOAT, INT, (ORIG(T2, 0x14058cd40)(nullptr, m), 0), (particula_ajusta_duracao(m), 0));
    }
    {
        typedef MS const char* (*T)(i32);
        auto g = [](Rng& r, float*, Args& x) { x.a = r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(16) - 2; };
        CASO("denuncia_nome", N, g, ESTRITO, INT, hash_texto(ORIG(T, 0x14057ae90)(x.a)), hash_texto(denuncia_nome(x.a)));
        typedef MS const char* (*T2)(i32, float);
        auto g2 = [](Rng& r, float*, Args& x) {
            x.a = r.n(4) - 1;
            const u32 b = 0x3fabf258u + static_cast<u32>(r.n(3));
            x.f[0] = r.n(3) == 0 ? pega<float>(reinterpret_cast<const float*>(&b), 0) : fv(r, 0, 3);
        };
        CASO("camera_hardpoint", N, g2, ESTRITO, INT, hash_texto(ORIG(T2, 0x14057b0d0)(x.a, x.f[0])), hash_texto(camera_hardpoint(x.a, x.f[0])));
        typedef MS u32 (*T3)(const char*);
        auto g3 = [](Rng& r, float* m, Args& x) {
            static const char hex[] = "0123456789abcdefABCDEF0123456789gG/:@`x\xb1\xff ";
            char* c = em<char>(m, 0);
            int k = 0;
            const int modo = r.n(3);
            if (modo) { c[k++] = '0'; if (modo == 1) c[k++] = r.n(2) ? 'x' : r.n(4) ? 'X' : r.n(2) ? 'Y' : '8'; }
            for (int n = r.n(12); n > 0; n--) c[k++] = hex[modo == 1 ? r.n(r.n(4) ? 22 : 42) : r.n(r.n(4) ? 10 : 42)];
            c[k] = '\0';
            x.a = r.n(200) == 0;
        };
        CASO("texto_para_u32", N, g3, ESTRITO, INT, ORIG(T3, 0x140590f10)(x.a ? nullptr : em<char>(m, 0)), texto_para_u32(x.a ? nullptr : em<char>(m, 0)));
    }
    {
        typedef MS void* (*T)(void*, const void*);
        auto g = [](Rng& r, float* m, Args& x) { bytes_rand(r, m, 0, 12); x.ptr(m, 4, 0); };
        CASO("camera_evento_inicia", N, g, ESTRITO, INT, rel(m, ORIG(T, 0x14057baf0)(m, m + 40)), rel(m, camera_evento_inicia(m, m + 40)));
    }
    {
        // a 0, def 16, groups 40 (9 pal.), ranges 130 (75 pal.), meters 600 (32), 0x1c 800 (7), 0x28 860 (10)
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 940;
            const int n = r.n(6), nf = r.n(6);
            bytes_rand(r, m, 600, 340);
            for (int k = 0; k < 6; k++) {
                poe<i32>(m, 40 + 9 * k + 8, r.n(4));
                poe<i32>(m, 130 + 75 * k + 74, r.n(4));
                vec(r, m, 130 + 75 * k + 67, 5, 5.0f);
                vec(r, m, 600 + 32 * k + 8, 2, 5.0f);
                vec(r, m, 800 + 7 * k, 3, 5.0f);
                poe<i32>(m, 800 + 7 * k + 3, r.n(4));
                poe<i32>(m, 800 + 7 * k + 4, r.n(2));
                poe<i32>(m, 860 + 10 * k, r.n(2));
            }
            x.ptr(m, 2, 600); x.ptr(m, 6, 800); x.ptr(m, 10, 860);
            poe<i32>(m, 16 + 5, n); x.ptr(m, 16 + 8, 40);
            poe<i32>(m, 16 + 10, nf); x.ptr(m, 16 + 14, 130);
            x.a = r.n(5);
        };
        typedef MS float (*TF)(const void*, const void*, i32);
        typedef MS u32 (*TU)(const void*, const void*, i32);
        typedef MS void (*TV)(void*, const void*, i32);
        CASO("grupo_fracao", N, g, FLOAT, RF, cru(ORIG(TF, 0x1405824f0)(m, m + 16, x.a)), cru(grupo_fracao(m, m + 16, x.a)));
        CASO("grupo_reinicia", N, g, ESTRITO, INT, (ORIG(TV, 0x140582540)(m, m + 16, x.a), 0), (grupo_reinicia(m, m + 16, x.a), 0));
        CASO("grupo_valor", N, g, ESTRITO, INT, ORIG(TU, 0x1405825b0)(m, m + 16, x.a), grupo_valor(m, m + 16, x.a));
        CASO("grupo_quadro", N, g, ESTRITO, INT, ORIG(TU, 0x1405825f0)(m, m + 16, x.a), grupo_quadro(m, m + 16, x.a));
        CASO("faixa_ativa", N, g, ESTRITO, INT, ORIG(TU, 0x140582630)(m, m + 16, x.a), faixa_ativa(m, m + 16, x.a));
        CASO("grupo_ativo", N, g, ESTRITO, INT, ORIG(TU, 0x140582680)(m, m + 16, x.a), grupo_ativo(m, m + 16, x.a));
        CASO("faixa_dispara", N, g, FLOAT, INT, (ORIG(TV, 0x1405829f0)(m, m + 16, x.a), 0), (faixa_dispara(m, m + 16, x.a), 0));
        typedef MS void (*T1)(void*);
        typedef MS void (*T2)(void*, const void*);
        CASO("medidor_reinicia", N, g, ESTRITO, INT, (ORIG(T1, 0x140583870)(m + 600), 0), (medidor_reinicia(m + 600), 0));
        CASO("faixa_inicia", N, g, FLOAT, INT, (ORIG(T2, 0x140586c50)(m + 800, m + 197), 0), (faixa_inicia(m + 800, m + 197), 0));
    }
    {
        typedef MS void (*T)(void*);
        auto g = [](Rng& r, float* m, Args&) {
            poe<i32>(m, 0, r.n(6)); poe<i32>(m, 20, r.n(8) - 1); poe<i32>(m, 21, r.n(9));
            poe<i32>(m, 22, r.n(2));
        };
        CASO("quadro_avanca", N, g, ESTRITO, INT, (ORIG(T, 0x1405832b0)(m), 0), (quadro_avanca(m), 0));
        typedef MS void (*T3)(void*, u32, u32);
        typedef MS void (*T5)(void*, u32, u64, float, u32);
        auto g2 = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 0, 40);
            x.a = static_cast<i32>(r.w()); x.b = static_cast<i32>(r.w()); x.f[0] = fv(r, -3, 3);
        };
        CASO("canal_padrao", N, g2, ESTRITO, INT, (ORIG(T3, 0x140584da0)(m, static_cast<u32>(x.a), static_cast<u32>(x.b)), 0),
             (canal_padrao(m, static_cast<u32>(x.a), static_cast<u32>(x.b)), 0));
        CASO("canal_inicia", N, g2, ESTRITO, INT, (ORIG(T5, 0x140583c10)(m, static_cast<u32>(x.a), 0xdeadull, x.f[0], static_cast<u32>(x.b)), 0),
             (canal_inicia(m, static_cast<u32>(x.a), x.f[0], static_cast<u32>(x.b)), 0));
        typedef MS i32 (*T4)(const void*);
        auto g3 = [](Rng& r, float* m, Args&) {
            m[10] = r.n(3) ? fv(r, -2, 2) : static_cast<float>(r.n(5) - 2) * 1e-6f;
            poe<i32>(m, 16, r.n(2)); poe<i32>(m, 19, r.n(2));
        };
        CASO("canal_em_movimento", N, g3, ESTRITO, INT, ORIG(T4, 0x1405854d0)(m), canal_em_movimento(m));
    }
    {
        typedef MS void (*T)(void*, float*, float*, float*, const void*, i32);
        auto g = [](Rng& r, float* m, Args& x) {
            x.a = r.n(12) == 0 ? -r.n(2) : 1 + r.n(3);  // inst 0 (24), mats 80 (16), mn 130, mx 134, def 140 (78)
            for (int k = 0; k < 3; k++) {
                quat(r, m, 24 * k); vec(r, m, 24 * k + 4, 3, 50.0f); m[24 * k + 7] = fv(r, 0.1f, 3);
                const int d = 140 + 78 * k;
                vec(r, m, d + 23, 4, 5.0f);
                quat(r, m, d + 35); vec(r, m, d + 39, 4, 5.0f);
                quat(r, m, d + 59); vec(r, m, d + 63, 4, 5.0f);
            }
        };
        CASO("colisao_atualiza", N, g, FLOAT, INT, (ORIG(T, 0x140584df0)(m, m + 80, m + 130, m + 134, m + 140, x.a), 0),
             (colisao_atualiza(m, m + 80, m + 130, m + 134, m + 140, x.a), 0));
    }
    {
        typedef MS void (*T)(float, float, float, float, float, float, float*);
        auto g = [](Rng& r, float*, Args& x) {
            x.f[2] = fv(r, 0, 0.5f); x.f[0] = fv(r, -0.7f, 0.7f); x.f[1] = fv(r, -4, 8);
            x.f[3] = fv(r, 0, 0.2f); x.f[4] = fv(r, 0, 0.1f);
            x.f[5] = r.n(3) == 0 ? x.f[1] + fv(r, -0.3f, 0.3f) : fv(r, -4, 8);
            if (r.n(30) == 0) x.f[5] = x.f[1] + static_cast<float>(r.n(3) - 1) * 1e-6f;
            if (r.n(30) == 0) x.f[5] = fv(r, -90, 90);
            if (r.n(12) == 0) x.f[0] = r.n(2) ? 0.0f : -0.0f;
        };
        CASO("gira_ate_angulo", N, g, FLOAT, INT, (ORIG(T, 0x140589b10)(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], m), 0),
             (gira_ate_angulo(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], m), 0));
        CASO("move_ate_valor", N, g, FLOAT, INT, (ORIG(T, 0x140589d20)(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], m), 0),
             (move_ate_valor(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], m), 0));
    }
    {
        typedef MS void* (*T)(void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 0x30a0 / 4 + 4;
            for (int k = 0; k < x.usado; k += 97) poe<u32>(m, k, r.w());
            for (int w : {6, 8, 20}) x.ptr(m, w, 0);
        };
        CASO("pool_embutido_inicia", N / 4, g, ESTRITO, INT, rel(m, ORIG(T, 0x140591030)(m)), rel(m, pool_embutido_inicia(m)));
        typedef MS i32 (*T1)(i32);
        typedef MS i32 (*T3)(u64, u64, i32);
        auto g2 = [](Rng& r, float*, Args& x) { x.a = r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(3) == 0 ? 8 * r.n(5) : r.n(10) - 1; };
        CASO("som_canais_do_tipo", N, g2, ESTRITO, INT, ORIG(T1, 0x1405918a0)(x.a), som_canais_do_tipo(x.a));
        CASO("som_formato_por_bits", N, g2, ESTRITO, INT, ORIG(T3, 0x140598ab0)(1, 2, x.a), som_formato_por_bits(x.a));
    }
    {
        typedef MS void (*T)(void*, void* const*);
        auto g = [](Rng& r, float* m, Args& x) {  // list 0, &node 8, nodes 16 + 8k
            const int n = 1 + r.n(5);
            x.ptr(m, 0, 16); x.ptr(m, 2, 16 + 8 * (n - 1)); x.ptr(m, 8, 16 + 8 * r.n(n));
            for (int k = 0; k < n; k++) {
                const int w = 16 + 8 * k;
                bytes_rand(r, m, w, 2);
                poe<u64>(m, w + 2, 0); poe<u64>(m, w + 4, 0);
                if (k) x.ptr(m, w + 2, w - 8); else { poe(m, w + 2, ~0ull); x.p[x.np++] = w + 2; }
                if (k + 1 < n) x.ptr(m, w + 4, w + 8); else { poe(m, w + 4, ~0ull); x.p[x.np++] = w + 4; }
            }
        };
        CASO("lista_move_para_fim", N, g, ESTRITO, INT, (ORIG(T, 0x140593b10)(m, em<void*>(m, 8)), 0), (lista_move_para_fim(m, em<void*>(m, 8)), 0));
    }
    {
        typedef MS void (*T)(void*, const void*, const void*);
        auto g = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 0, 80);
            for (int o : {0x18, 0x28, 0x30, 0x1c}) m[20 + o / 4] = fv(r, -0.2f, 1.5f);
            m[20 + 0x48 / 4] = fv(r, 0, 8000);
            for (int o : {0xc, 0x10, 0x14, 0x24, 0x2c}) poe<i32>(m, 20 + o / 4, r.extremo && r.n(4) == 0 ? static_cast<i32>(r.w()) : r.n(12000) - 10500);
            if (r.n(8) == 0) poe<i32>(m, 20 + 0x24 / 4, r.n(3) - 10001);
            x.a = r.n(4) == 0;
        };
        CASO("reverb_para_interno", N, g, FLOAT, INT, (ORIG(T, 0x1405982f0)(m, m + 20, x.a ? m + 50 : nullptr), 0),
             (reverb_para_interno(m, m + 20, x.a ? m + 50 : nullptr), 0));
        typedef MS void (*T2)(void*, const void*, void*);
        auto g2 = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 0, 80);
            m[30 + 8] = r.n(4) == 0 ? static_cast<float>(r.n(20) - 10) * 0.5f : fv(r, -5000, 5000);
            x.a = r.n(3) != 0;
        };
        CASO("reverb_de_interno", N, g2, ESTRITO, INT, (ORIG(T2, 0x14059a120)(m, m + 30, x.a ? m + 60 : nullptr), 0),
             (reverb_de_interno(m, m + 30, x.a ? m + 60 : nullptr), 0));
    }
    {
        typedef MS void (*T)(const void*, const float*, float, float, float);
        auto g = [](Rng& r, float* m, Args& x) {  // c 0, cfg 210, ptrs 420, nos 430 (170 each)
            x.usado = 430 + 170 * 4;
            const int n = r.n(20) == 0 ? -1 : r.n(5);
            m[0x270 / 4] = r.n(2) ? (r.n(2) ? 0.0f : -0.0f) : fv(r, -1, 1);
            poe<i32>(m, 0x178 / 4, n);
            x.ptr(m, 0x170 / 4, 420);
            x.ptr(m, 0x328 / 4, 210);
            vec(r, m, 210 + 0x320 / 4, 5, 3.0f);
            for (int k = 0; k < 4; k++) {
                const int o = 430 + 170 * k;
                x.ptr(m, 420 + 2 * k, o);
                m[o + 0x1d4 / 4] = fv(r, 0, 1);
                m[o + 0x1e4 / 4] = fv(r, 0, 2);
                vec(r, m, o + 0x288 / 4, 6, 1.0f);
            }
            vec(r, m, 200, 2, 1.0f);
            x.f[0] = fv(r, 0, 2); x.f[1] = fv(r, -10, 10); x.f[2] = r.n(3) == 0 ? 0.0166666675f : fv(r, 0, 0.1f);
        };
        CASO("ondula_malha", N, g, FLOAT, INT, (ORIG(T, 0x14059d490)(m, m + 200, x.f[0], x.f[1], x.f[2]), 0),
             (ondula_malha(m, m + 200, x.f[0], x.f[1], x.f[2]), 0));
    }
    {
        typedef MS u32 (*T)(const void*, u32);
        auto g = [](Rng& r, float* m, Args& x) {
            for (int k = 0x94 / 4; k <= 0xb0 / 4; k++) poe<u32>(m, k, r.n(3) == 0 ? r.w() : static_cast<u32>(r.n(4) == 0 ? 0 : r.n(1000)));
            x.a = r.n(3) == 0 ? static_cast<i32>(r.w()) : r.n(1000);
        };
        CASO("som_posicao_total", N, g, ESTRITO, INT, ORIG(T, 0x14059bb60)(m, static_cast<u32>(x.a)), som_posicao_total(m, static_cast<u32>(x.a)));
        CASO("som_quadros_para_tempo", N, g, ESTRITO, INT, ORIG(T, 0x14059bc00)(m, static_cast<u32>(x.a)), som_quadros_para_tempo(m, static_cast<u32>(x.a)));
        typedef MS void (*T2)(void*, void*);
        auto g2 = [](Rng& r, float* m, Args&) { bytes_rand(r, m, 0, 40); };
        CASO("padrao_music_group", N, g2, ESTRITO, INT, (ORIG(T2, 0x14059bba0)(nullptr, m), 0), (padrao_music_group(m), 0));
        CASO("padrao_reverb_group", N, g2, ESTRITO, INT, (ORIG(T2, 0x14059be50)(nullptr, m), 0), (padrao_reverb_group(m), 0));
    }
}

}  // namespace

int main(int argc, char** argv) { return principal(argc, argv, testes); }
