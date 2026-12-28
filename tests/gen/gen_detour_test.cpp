// Host test of the GENERATED DETOUR, with made-up functions (tests/gen/funcoes_teste.lista).
// Proves the generator works for NEW functions: handles null, partial overlap,
// large output (>4 KiB) and partial output without false positives, and FLAGS a real difference.
// Runs on Linux (needs no Windows/asm): calls the detour directly.

#include <cstdio>
#include <cstring>
#include <vector>

#include "d3priv/detour_apoio.hpp"
#include "d3priv/registry.hpp"

// "Our" impls (need to exist before the generated detour).
namespace d3priv {
void t_igual(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
void t_difere(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
void t_grande(float* out, const float* a) { out[0] = a[0]; }
void t_parcial(float* out, const float* a) { out[0] = a[0]; }       // only [0]
void t_overlap(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
void t_nulo(const float* a, float* out) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
}  // namespace d3priv

namespace d3priv::win {
#include "teste/detours.inc"
}  // namespace d3priv::win

// Fake "originals".
namespace {
void orig_igual(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
void orig_difere(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i] + 1.0f; }
void orig_grande(float* out, const float* a) { out[0] = a[0]; }
void orig_parcial(float* out, const float* a) { out[0] = a[0]; }    // only [0] (like ours)
void orig_overlap(float* out, const float* a) { for (int i = 0; i < 4; ++i) out[i] = a[i]; }
void orig_nulo(const float* a, float* out) { if (a) for (int i = 0; i < 4; ++i) out[i] = a[i]; }

int falhas = 0;
using d3priv::Entry;
using d3priv::Mode;

void check(bool ok, const char* q) { if (!ok) { std::printf("FALHOU: %s\n", q); ++falhas; } }
#define NOVA(e) Entry e("t", 0, {}); e.modo = Mode::comparar
}  // namespace

int main() {
    using namespace d3priv::win;
    float a[4] = {1, 2, 3, 4};

    // t_igual: ours == original -> no difference, no skip.
    {
        NOVA(e); g_t_igual_entry = &e; g_t_igual_orig = &orig_igual;
        float out[4] = {0, 0, 0, 0};
        t_igual_detour(out, a);
        check(e.diferencas == 0 && e.nao_comparadas == 0, "t_igual: 0 dif / 0 pulo");
    }
    // t_difere: original writes a+1 -> FLAGS (proves the test fails).
    {
        NOVA(e); g_t_difere_entry = &e; g_t_difere_orig = &orig_difere;
        float out[4] = {0, 0, 0, 0};
        t_difere_detour(out, a);
        check(e.diferencas == 1, "t_difere: acusa 1 diferenca");
    }
    // t_grande: output > 4 KiB -> not compared, no buffer on the stack, no diff.
    {
        NOVA(e); g_t_grande_entry = &e; g_t_grande_orig = &orig_grande;
        std::vector<float> out(2048, 0.0f);
        t_grande_detour(out.data(), a);
        check(e.nao_comparadas == 1 && e.diferencas == 0, "t_grande: nao comparada");
    }
    // t_parcial: original writes only [0]; output init avoids a false positive.
    {
        NOVA(e); g_t_parcial_entry = &e; g_t_parcial_orig = &orig_parcial;
        float out[4] = {7, 7, 7, 7};
        t_parcial_detour(out, a);
        check(e.diferencas == 0 && e.nao_comparadas == 0, "t_parcial: sem falso positivo");
    }
    // t_overlap: output = a+1 (partial overlap) -> not compared.
    {
        NOVA(e); g_t_overlap_entry = &e; g_t_overlap_orig = &orig_overlap;
        float buf[5] = {1, 2, 3, 4, 0};
        t_overlap_detour(buf + 1, buf);  // out = a+1
        check(e.nao_comparadas == 1, "t_overlap: sobreposicao parcial nao comparada");
    }
    // t_nulo: null pointer -> original only, not compared, no crash.
    {
        NOVA(e); g_t_nulo_entry = &e; g_t_nulo_orig = &orig_nulo;
        float out[4] = {0, 0, 0, 0};
        t_nulo_detour(nullptr, out);
        check(e.nao_comparadas == 1 && e.diferencas == 0, "t_nulo: nulo nao comparado");
    }

    std::printf(falhas ? "gen_detour_test: %d falha(s)\n" : "gen_detour_test: OK\n", falhas);
    return falhas ? 1 : 0;
}
