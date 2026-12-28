#pragma once

// Phase 3b trace file format (capture-and-replay).
//
// The DLL, in game, OBSERVES the original function: writes a Cabecalho once and, per
// call, a Reg followed by its Blobs (memory regions). Later, offline on
// Linux, replay_runner reads the file, restores the INPUT blobs, calls our
// d3priv:: and compares return + OUTPUT blobs byte for byte against the recorded ones.
//
// Everything little-endian (x64). Packed structures: the on-disk layout is the in-memory
// layout. The file is: Cabecalho, then N× (Reg, n_blobs_in+n_blobs_out × (Blob +
// tam bytes)). Append-only; each Reg is self-contained (can be read by streaming).

#include <cstdint>

namespace d3priv::trace {

inline constexpr char kMagic[8] = {'D', '3', 'T', 'R', 'A', 'C', 'E', '\0'};
inline constexpr std::uint32_t kVersao = 1;
inline constexpr std::uint64_t kBaseImagem = 0x140000000ull;

// quando: at what moment the blob was read.
enum Quando : std::uint8_t { kEntrada = 0, kSaida = 1 };

#pragma pack(push, 1)

// Once, at the start of the file.
struct Cabecalho {
    char magic[8];              // "D3TRACE\0"
    std::uint32_t versao;       // kVersao
    std::uint32_t reservado;    // 0
    std::uint8_t sha_exe[32];   // exe SHA-256; guards against a trace from another build
    std::uint64_t base_imagem;  // kBaseImagem (0x140000000)
    std::uint64_t t_inicio_ms;  // epoch in ms (informational)
};

// One per captured call. Followed by (n_blobs_in + n_blobs_out) blobs.
struct Reg {
    std::uint32_t func_rva;     // function address − base_imagem
    std::uint32_t seq;          // per-function sequence (0,1,2,…)
    std::uint64_t args_int[4];  // rcx, rdx, r8, r9 on entry
    std::uint64_t args_xmm[4];  // xmm0..3 (low 64 bits) on entry
    std::uint64_t pilha[6];     // 5th+ stack arguments (shadow space already subtracted)
    std::uint64_t ret_int;      // rax after the original
    std::uint64_t ret_xmm;      // xmm0 (low 64 bits) after the original
    std::uint16_t n_blobs_in;   // number of input blobs
    std::uint16_t n_blobs_out;  // number of output blobs
    std::uint32_t reservado;    // 0
};

// Precedes each memory region. Right after this header come `tam` bytes.
struct Blob {
    std::uint64_t va;        // source virtual address in the game process
    std::uint32_t tam;       // size in bytes
    std::uint8_t quando;     // When (kEntrada / kSaida)
    std::uint8_t de_arg;     // index of the arg the pointer came from (informational; 0xFF = fixed)
    std::uint16_t reservado; // 0
};

#pragma pack(pop)

static_assert(sizeof(Cabecalho) == 64, "Cabecalho deve ter 64 bytes");
static_assert(sizeof(Reg) == 144, "Reg deve ter 144 bytes");
static_assert(sizeof(Blob) == 16, "Blob deve ter 16 bytes");

}  // namespace d3priv::trace
