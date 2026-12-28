// Differential of get_message_info against the original (0x1408a6e00) in the exe mapped
// at 0x140000000: opcodes 0..0x240 and some extremes.
//
// Usage: msginfo_runner <exe>
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude -I. tools/msginfo_runner.cpp
//   src/portable/netmsg.cpp
#include "d3priv/netmsg.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

namespace {

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - 0x140000000ull); }

    // Same technique as tests/nativo/math_nativo.cpp: copies the sections to the real VA.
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

using Original = int(__attribute__((ms_abi)) *)(int, const void**, std::int32_t*, const char**);

// Outputs pre-filled with a sentinel: detects one write too many or too few.
struct Saida {
    const void* tipo = reinterpret_cast<const void*>(0x5a5a5a5a5a5a5a5aull);
    std::int32_t tam = 0x5a5a5a5a;
    const char* nome = reinterpret_cast<const char*>(0x5a5a5a5a5a5a5a5aull);
    int ret = 0;
};

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "uso: %s <exe>\n", argv[0]);
        return 2;
    }
    Arena ar;
    if (!ar.carrega(argv[1])) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", argv[1]);
        return 2;
    }
    const auto original = reinterpret_cast<Original>(ar.at(0x1408a6e00ull));

    std::vector<int> ops;
    for (int op = 0; op <= 0x240; op++) ops.push_back(op);
    for (int op : {-1, INT_MIN, INT_MAX, 0x10001}) ops.push_back(op);

    long difs = 0, com_tipo = 0;
    for (int op : ops) {
        Saida a, b;
        a.ret = original(op, &a.tipo, &a.tam, &a.nome);
        b.ret = d3priv::get_message_info(op, &b.tipo, &b.tam, &b.nome);
        com_tipo += a.ret != 0;
        if (a.tipo != b.tipo || a.tam != b.tam || a.nome != b.nome || a.ret != b.ret) {
            difs++;
            std::printf("op %d: original (%p, %d, %p) ret %d; nossa (%p, %d, %p) ret %d\n", op,
                        a.tipo, a.tam, static_cast<const void*>(a.nome), a.ret, b.tipo, b.tam,
                        static_cast<const void*>(b.nome), b.ret);
        }
    }
    std::printf("get_message_info: %zu casos (%ld com tipo), %ld diferencas\n", ops.size(), com_tipo, difs);
    return difs ? 1 : 0;
}
