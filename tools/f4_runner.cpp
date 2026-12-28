// F4 runner — verificacao diferencial offline de funcoes TIER A escalares.
// Carrega o exe (Arena do core_harness: mmap em 0x140000000, IAT, mprotect),
// varre o registro F4 e, por assinatura, chama a ORIGINAL (ms_abi) contra a
// reimpl portavel com os MESMOS bits de entrada, comparando o resultado bit a
// bit sobre 3 sementes. difs=0 => reimpl byte-exata.
//   uso: f4_runner [exe] [N_por_semente]
#include "core_harness.hpp"  // Arena ar, Rng, MS, u32/u64, <cstdio> etc.

#include "d3priv/f4.hpp"

using namespace d3priv;

namespace {

inline u32 fbits(float f) { u32 u; std::memcpy(&u, &f, 4); return u; }
inline float fval(u64 b) { float f; u32 u = static_cast<u32>(b); std::memcpy(&f, &u, 4); return f; }
// Int com vies p/ bordas e p/ as chaves de tabela (centenas 0..400 e vizinhos).
inline int int_especial(Rng& rng) {
    static const u32 esp[] = {0, 1, 0xffffffff, 99, 100, 101, 199, 200, 201, 299, 300, 301,
        399, 400, 401, 500, 0x7fffffff, 0x80000000};
    return static_cast<int>(rng.n(2) ? esp[rng.n(18)] : rng.w());
}
// Convencao do projeto (core_harness): em retorno float, NaN==NaN e tolerado
// (payload de NaN nao e comportamento significativo; depende de flags do compilador).

long testa(const F4Entry& e, long N, u64 seed) {
    u64 h = seed;
    for (const char* c = e.nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    void* O = ar.at(e.va);
    long difs = 0;
    auto rel = [&](const char* fmt_hit) { (void)fmt_hit; };
    (void)rel;
    for (long i = 0; i < N; i++) {
        rng.extremo = (i >= N / 2);
        bool dif = false, fret = true;
        u32 ab[9] = {};
        u64 ro = 0, rn = 0;
        switch (e.sig) {
            case SIG_I_F: {
                fret = false;
                float a = rng.especial(); ab[0] = fbits(a);
                auto o = reinterpret_cast<MS int (*)(float)>(O);
                auto r = reinterpret_cast<int (*)(float)>(e.reimpl);
                ro = static_cast<u32>(o(a)); rn = static_cast<u32>(r(a));
                dif = ro != rn;
                break;
            }
            case SIG_F_FF: {
                float a = rng.especial(), b = rng.especial();
                ab[0] = fbits(a); ab[1] = fbits(b);
                auto o = reinterpret_cast<MS float (*)(float, float)>(O);
                auto r = reinterpret_cast<float (*)(float, float)>(e.reimpl);
                ro = fbits(o(a, b)); rn = fbits(r(a, b));
                dif = ro != rn;
                break;
            }
            case SIG_F_5F: {
                float v[5];
                for (int k = 0; k < 5; k++) { v[k] = rng.especial(); ab[k] = fbits(v[k]); }
                auto o = reinterpret_cast<MS float (*)(float, float, float, float, float)>(O);
                auto r = reinterpret_cast<float (*)(float, float, float, float, float)>(e.reimpl);
                ro = fbits(o(v[0], v[1], v[2], v[3], v[4]));
                rn = fbits(r(v[0], v[1], v[2], v[3], v[4]));
                dif = ro != rn;
                break;
            }
            case SIG_F_9F: {
                float v[9];
                for (int k = 0; k < 9; k++) { v[k] = rng.especial(); ab[k] = fbits(v[k]); }
                using Fn = float (*)(float, float, float, float, float, float, float, float, float);
                auto o = reinterpret_cast<MS Fn>(O);
                auto r = reinterpret_cast<Fn>(e.reimpl);
                ro = fbits(o(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]));
                rn = fbits(r(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]));
                dif = ro != rn;
                break;
            }
            case SIG_I_II:
            case SIG_I_K7I: {
                fret = false;
                const int a = e.sig == SIG_I_K7I ? rng.n(7) : int_especial(rng);
                const int b = int_especial(rng);
                ab[0] = static_cast<u32>(a); ab[1] = static_cast<u32>(b);
                auto o = reinterpret_cast<MS int (*)(int, int)>(O);
                auto r = reinterpret_cast<int (*)(int, int)>(e.reimpl);
                ro = static_cast<u32>(o(a, b)); rn = static_cast<u32>(r(a, b));
                dif = ro != rn;
                break;
            }
            default: break;
        }
        if (dif && fret && std::isnan(fval(ro)) && std::isnan(fval(rn))) dif = false;
        if (dif) {
            if (difs < 3)
                std::printf("  %s dif: args=[%08x %08x %08x %08x %08x %08x %08x %08x %08x] "
                            "orig=%08llx reimpl=%08llx\n",
                            e.nome, ab[0], ab[1], ab[2], ab[3], ab[4], ab[5], ab[6], ab[7], ab[8],
                            (unsigned long long)ro, (unsigned long long)rn);
            difs++;
        }
    }
    return difs;
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    registrar_f4_float();
    registrar_f4_int_med();
    // registrar_f4_int_small(); // worker , quando existir

    const u64 seeds[3] = {1, 2, 0x5eed1234ull};
    long total = 0;
    int ok = 0;
    for (const auto& e : f4_registro()) {
        long d = 0;
        for (u64 s : seeds) d += testa(e, N, s);
        std::printf("%-16s 0x%llx  N=%ld x3  difs=%ld  %s\n", e.nome,
                    (unsigned long long)e.va, N, d, d == 0 ? "OK" : "XX");
        if (d == 0) ok++;
        total += d;
    }
    std::printf("\n=== F4 TIER A: %d/%zu OK, total difs=%ld ===\n", ok, f4_registro().size(), total);
    return total == 0 ? 0 : 1;
}
