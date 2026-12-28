// F3b: differential of the 3 thin setter recv handlers against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: handlers_runner <exe> [N]   (N cases per seed, default 300000)
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude -I. tools/handlers_runner.cpp
//   src/portable/nethandlers.cpp
//
// The handlers read the object via get_singleton (global state). The entry of each
// getter is replaced in the mapped exe by "movabs rax, &buf_orig; ret"; the original
// handler writes to buf_orig, our reimpl to buf_ours, and we compare them entirely.
#include "d3priv/nethandlers.hpp"

#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

#define D3PRIV_MSABI __attribute__((ms_abi))

namespace {

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - 0x140000000ull); }
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { std::uint32_t x; std::memcpy(&x, &d[o], 4); return x; };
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

Arena ar;

constexpr std::size_t kBuf = 0x20000;
alignas(16) std::uint8_t buf_orig[kBuf];
alignas(16) std::uint8_t buf_ours[kBuf];

// 12-byte stub at the getter entry: movabs rax, &buf_orig; ret.
bool patcha_getter(std::uint64_t va) {
    std::uint8_t stub[12] = {0x48, 0xb8, 0, 0, 0, 0, 0, 0, 0, 0, 0xc3, 0};
    const std::uint64_t alvo = reinterpret_cast<std::uint64_t>(buf_orig);
    std::memcpy(stub + 2, &alvo, sizeof alvo);
    constexpr std::size_t kStub = 11;  // 2 (opcode) + 8 (imm64) + 1 (ret)
    const std::uint64_t pg = static_cast<std::uint64_t>(sysconf(_SC_PAGESIZE));
    const std::uint64_t ini = va & ~(pg - 1);
    const std::size_t len = ((va + kStub + pg - 1) & ~(pg - 1)) - ini;  // covers a stub across 2 pages
    if (mprotect(ar.at(ini), len, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) return false;
    std::memcpy(ar.at(va), stub, kStub);
    return mprotect(ar.at(ini), len, PROT_READ | PROT_EXEC) == 0;
}

using Fn = void(D3PRIV_MSABI*)(std::uint64_t rcx, std::uint64_t rdx);
using Nossa = void (*)(std::uint8_t*, std::uint32_t) noexcept;

struct Handler {
    const char* nome;
    std::uint64_t va, getter;
    bool valor_em_rcx;
    Nossa nossa;
};

constexpr Handler kHandlers[] = {
    {"recv_endoftick", 0x1401ca030, 0x1401c96b0, true, d3priv::recv_endoftick},
    {"recv_playerintval", 0x1401c2330, 0x14073f020, false, d3priv::recv_playerintval},
    {"recv_worldstatus", 0x140261860, 0x140778500, false, d3priv::recv_worldstatus},
};

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "uso: handlers_runner <exe> [N]\n"); return 2; }
    const long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (N <= 0) { std::fprintf(stderr, "N inválido: %s\n", argv[2]); return 2; }
    if (!ar.carrega(argv[1])) { std::fprintf(stderr, "falha ao mapear %s\n", argv[1]); return 2; }

    long total_difs = 0;
    for (const Handler& h : kHandlers) {
        if (!patcha_getter(h.getter)) {
            std::fprintf(stderr, "falha ao patchar getter de %s\n", h.nome);
            return 2;
        }
        const Fn original = reinterpret_cast<Fn>(ar.at(h.va));
        long casos = 0, difs = 0;
        for (const std::uint64_t seed : {1ull, 2ull, 0x5eed1234ull}) {
            std::mt19937_64 rng(seed);
            for (long i = 0; i < N; i++) {
                for (std::size_t k = 0; k < kBuf; k += 8) {
                    const std::uint64_t x = rng();
                    std::memcpy(buf_orig + k, &x, sizeof x);
                }
                std::memcpy(buf_ours, buf_orig, kBuf);
                const auto rcx = static_cast<std::uint32_t>(rng());  // key (or value)
                const auto rdx = static_cast<std::uint32_t>(rng());  // value
                original(rcx, rdx);
                h.nossa(buf_ours, h.valor_em_rcx ? rcx : rdx);
                casos++;
                if (std::memcmp(buf_orig, buf_ours, kBuf) == 0) continue;
                if (difs < 10) {
                    const auto onde = std::mismatch(buf_orig, buf_orig + kBuf, buf_ours).first - buf_orig;
                    std::printf("  DIF %s seed=0x%llx caso=%ld offset=0x%tx\n", h.nome,
                                (unsigned long long)seed, i, onde);
                }
                difs++;
            }
        }
        std::printf("%s: %ld casos, difs=%ld\n", h.nome, casos, difs);
        total_difs += difs;
    }
    return total_difs ? 1 : 0;
}
