#pragma once

// Phase 3b trace file writer. Portable (Linux g++ and MSVC): uses only
// <cstdio> + <mutex>, to serve both the offline generator (trace_synth) and
// the capture detours in the DLL. Thread-safe and flushes per record, so that a
// game hang does not lose what was already captured.

#include "d3priv/trace.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <mutex>

namespace d3priv::trace {

// A memory region to write: the Blob header (va/tam/quando/de_arg) + the bytes.
struct BlobRef {
    Blob meta;
    const void* dados;  // meta.tam bytes
};

class Writer {
public:
    Writer() = default;
    ~Writer() { fechar(); }
    Writer(const Writer&) = delete;
    Writer& operator=(const Writer&) = delete;

    // Opens the file (truncates) and writes the Cabecalho. false if it does not open.
    [[nodiscard]] bool abrir(const char* caminho, const std::uint8_t sha_exe[32],
                             std::uint64_t base_imagem) noexcept;

    [[nodiscard]] bool aberto() const noexcept { return arq_ != nullptr; }

    // Writes a Reg followed by its n blobs (n must be reg.n_blobs_in + reg.n_blobs_out,
    // in order: inputs then outputs). Thread-safe; flushes. false on write error.
    [[nodiscard]] bool grava(const Reg& reg, const BlobRef* blobs, std::size_t n) noexcept;

    void fechar() noexcept;

private:
    std::FILE* arq_ = nullptr;
    std::mutex mtx_;
};

}  // namespace d3priv::trace
