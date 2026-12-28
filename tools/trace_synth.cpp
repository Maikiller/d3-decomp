// Simulates what the capture DLL would write (Phase 3b), using the ORIGINAL exe function
// mapped at 0x140000000. The generated trace is consumed by tools/replay_runner.cpp.
// Uses the same d3priv::trace::Writer as the Windows side, to exercise it on Linux.
//
// Usage: trace_synth <exe> <saida.bin> [crc32|msginfo]   (default: crc32)
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude -I. tools/trace_synth.cpp
//   src/portable/crc32.cpp src/portable/trace_writer.cpp -o /tmp/trace_synth
#include "d3priv/trace.hpp"
#include "d3priv/trace_writer.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

namespace {

namespace tr = d3priv::trace;

constexpr std::uint32_t kRvaCrc32 = 0xc24b70;
constexpr std::uint32_t kChamadas = 2000;
constexpr std::size_t kMaxTam = 4096;
constexpr std::uint64_t kVaFicticio = 0x50000000ull;
constexpr std::uint32_t kRvaMsgInfo = 0x8a6e00;
constexpr int kMaxOpcode = 0x230;

using Crc32Original = std::uint32_t(__attribute__((ms_abi)) *)(std::uint32_t, const void*,
                                                               std::uint64_t);
using MsgInfoOriginal = int(__attribute__((ms_abi)) *)(int, const void**, std::int32_t*,
                                                       const char**);

// Copy of the Arena of tools/orig_runner.cpp.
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

bool sintetiza_crc32(const Arena& ar, tr::Writer& w, std::uint32_t& gravados) {
    const auto original = reinterpret_cast<Crc32Original>(ar.at(tr::kBaseImagem + kRvaCrc32));

    std::mt19937 rng(7);
    std::vector<unsigned char> buf;
    std::uint64_t desloc = 0;
    for (std::uint32_t i = 0; i < kChamadas; i++) {
        const std::uint32_t seed = static_cast<std::uint32_t>(rng());
        buf.resize(rng() % (kMaxTam + 1));
        for (auto& b : buf) b = static_cast<unsigned char>(rng());

        const std::uint64_t va = kVaFicticio + desloc;
        desloc += buf.size();

        tr::Reg reg{};
        reg.func_rva = kRvaCrc32;
        reg.seq = i;
        reg.args_int[0] = seed;
        reg.args_int[1] = va;
        reg.args_int[2] = buf.size();
        reg.ret_int = original(seed, buf.data(), buf.size());
        reg.n_blobs_in = 1;
        reg.n_blobs_out = 0;

        tr::BlobRef blob{};
        blob.meta.va = va;
        blob.meta.tam = static_cast<std::uint32_t>(buf.size());
        blob.meta.quando = tr::kEntrada;
        blob.meta.de_arg = 1;
        blob.dados = buf.data();

        if (!w.grava(reg, &blob, 1)) {
            return false;
        }
    }
    gravados = kChamadas;
    return true;
}

// Outputs via out-pointer: one kSaida blob per pointer the original filled.
bool sintetiza_msginfo(const Arena& ar, tr::Writer& w, std::uint32_t& gravados) {
    const auto original = reinterpret_cast<MsgInfoOriginal>(ar.at(tr::kBaseImagem + kRvaMsgInfo));

    for (int opcode = 1; opcode <= kMaxOpcode; opcode++) {
        // Non-null sentinel: if the original stops writing, the replay flags it.
        const void* tipo = reinterpret_cast<const void*>(~std::uintptr_t{0});
        std::int32_t tam = -1;
        const char* nome = nullptr;
        const int ret = original(opcode, &tipo, &tam, &nome);

        tr::Reg reg{};
        reg.func_rva = kRvaMsgInfo;
        reg.seq = static_cast<std::uint32_t>(opcode);
        reg.args_int[0] = static_cast<std::uint64_t>(opcode);
        reg.ret_int = static_cast<std::uint32_t>(ret);
        reg.n_blobs_in = 0;
        reg.n_blobs_out = ret ? 3 : 2;

        // va = 0: the out-pointers are locals of this generator, without a game address.
        const tr::BlobRef blobs[3] = {
            {{0, sizeof tipo, tr::kSaida, 1, 0}, &tipo},
            {{0, sizeof tam, tr::kSaida, 2, 0}, &tam},
            {{0, sizeof nome, tr::kSaida, 3, 0}, &nome},
        };
        if (!w.grava(reg, blobs, reg.n_blobs_out)) return false;
    }
    gravados = kMaxOpcode;
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    const char* cobaia = argc == 4 ? argv[3] : "crc32";
    const bool msginfo = std::strcmp(cobaia, "msginfo") == 0;
    if ((argc != 3 && argc != 4) || (!msginfo && std::strcmp(cobaia, "crc32") != 0)) {
        std::fprintf(stderr, "uso: %s <exe> <saida.bin> [crc32|msginfo]\n", argv[0]);
        return 2;
    }
    Arena ar;
    if (!ar.carrega(argv[1])) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", argv[1]);
        return 2;
    }
    tr::Writer w;
    if (!w.abrir(argv[2], nullptr, tr::kBaseImagem)) {  // null sha_exe: synthetic trace
        std::fprintf(stderr, "nao consegui criar %s\n", argv[2]);
        return 2;
    }

    std::uint32_t gravados = 0;
    if (!(msginfo ? sintetiza_msginfo : sintetiza_crc32)(ar, w, gravados)) {
        std::fprintf(stderr, "erro de escrita em %s\n", argv[2]);
        return 2;
    }
    w.fechar();
    std::printf("%u registros gravados em %s\n", gravados, argv[2]);
    return 0;
}
