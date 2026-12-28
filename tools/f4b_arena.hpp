// F4B arena — infra REUSÁVEL do harness TIER B (fonte única da verdade; dono: a
// frente float/equipe). Cada frente TIER B = runner FINO próprio que inclui este
// header (Arena, Rng, preenche, roda<>, R0/R1/R2, kBuf, MS) + seus blocos run() +
// main. Assim NÃO há colisão num run() compartilhado entre frentes.
//
// Modelo: buffer de bytes único; cada arg aponta p/ uma região disjunta. Preenche
// aleatório (floats especiais + ints), copia p/ os 2 lados, chama a ORIGINAL
// (ms_abi, mmap em 0x140000000) x reimpl, compara o BUFFER INTEIRO + retorno byte
// a byte. Em campo float, NaN==NaN tolerado. Só Linux x86-64.
#ifndef D3PRIV_F4B_ARENA_HPP
#define D3PRIV_F4B_ARENA_HPP

#include <sys/mman.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

#define MS __attribute__((ms_abi))

namespace f4b {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

struct Arena {
    char* base = nullptr;
    void* at(u64 va) const { return base + (va - 0x140000000ull); }
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { u32 x; std::memcpy(&x, &d[o], 4); return x; };
        const std::size_t pe = r(0x3c), op = pe + 24;
        std::uint16_t ns, so;
        std::memcpy(&ns, &d[pe + 6], 2);
        std::memcpy(&so, &d[pe + 20], 2);
        void* m = mmap(reinterpret_cast<void*>(0x140000000ull), r(op + 56), PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (m != reinterpret_cast<void*>(0x140000000ull)) return false;
        base = static_cast<char*>(m);
        for (int i = 0; i < ns; i++) {
            const std::size_t s = op + so + 40 * i;
            std::memcpy(base + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
        }
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

inline Arena ar;

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;
    explicit Rng(u64 s) : g(s) {}
    u32 w() { return static_cast<u32>(g()); }
    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    float especial() {
        static const u32 esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000,
            0x7fc00000, 0x7fc0dead, 0x7f800001, 1, 0x807fffff, 0x7f7fffff, 0x4b000000, 0x4f000000,
            0x40000000, 0xc0000000};
        const u32 u = (g() & 1) ? esp[g() % 16] : w();
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
};

constexpr int kBuf = 2048;  // >= 0x478: comporta o span do baker geometrico (this ate 0x474)
// Regiões disjuntas no buffer: arg0@R0, arg1@R1, arg2@R2, arg3@R3 (todas 16-align).
// R2/R3 servem p/ matrizes lidas por mulps-mem (operando ALINHADO obrigatório).
constexpr int R0 = 0, R1 = 0x100, R2 = 0x180, R3 = 0x200;

// Preenche o buffer com campos float especiais e alguns inteiros pequenos.
inline void preenche(Rng& r, char* m) {
    for (int i = 0; i < kBuf; i += 4) {
        u32 v;
        if (r.g() % 3 == 0) {
            v = static_cast<u32>(static_cast<std::int32_t>(r.g() % 4096) - 2048);
        } else {
            float f = r.especial();
            if (!r.extremo && (r.g() & 1)) f = r.uni(-2000.0f, 2000.0f);
            std::memcpy(&v, &f, 4);
        }
        std::memcpy(m + i, &v, 4);
    }
}

inline long g_total = 0;

// orig/reimpl recebem o buffer e devolvem o retorno (u64); comparamos o buffer
// todo + o retorno (ponteiro devolvido p/ dentro do buffer -> compara por offset).
template <class Setup, class Orig, class Nossa>
void roda(const char* nome, long N, u64 seed, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    alignas(16) char base[kBuf], mo[kBuf], mn[kBuf];
    long casos = 0, difs = 0, nan_only = 0;
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        preenche(rng, base);
        setup(rng, base);
        std::memcpy(mo, base, kBuf);
        std::memcpy(mn, base, kBuf);
        u64 ro = o(mo), rn = nv(mn);
        auto norm = [](u64 x, char* buf) {
            const u64 b = reinterpret_cast<u64>(buf);
            return (x >= b && x < b + kBuf) ? x - b : x;
        };
        ro = norm(ro, mo);
        rn = norm(rn, mn);
        casos++;
        bool dif = (ro != rn), nan = false;
        int onde = -1;
        for (int k = 0; k < kBuf; k += 4) {
            if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
            float fo, fn;
            std::memcpy(&fo, mo + k, 4);
            std::memcpy(&fn, mn + k, 4);
            if (std::isnan(fo) && std::isnan(fn)) { nan = true; continue; }
            dif = true;
            if (onde < 0) onde = k;
        }
        if (dif) {
            if (difs < 5)
                std::printf("  DIF %s caso=%ld ret=%llu/%llu off=0x%x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            difs++;
            g_total++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-16s casos=%ld difs=%ld nan_only=%ld %s\n", nome, casos, difs, nan_only,
                difs == 0 ? "OK" : "XX");
}

}  // namespace f4b

#endif
