#pragma once

// Writer do arquivo de traço da Fase 3b. Portável (Linux g++ e MSVC): usa só
// <cstdio> + <mutex>, para servir tanto ao gerador offline (trace_synth) quanto
// aos detours de captura na DLL. Thread-safe e com flush por registro, para que um
// travamento do jogo não perca o que já foi capturado.

#include "d3priv/trace.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <mutex>

namespace d3priv::trace {

// Uma região de memória a gravar: o cabeçalho Blob (va/tam/quando/de_arg) + os bytes.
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

    // Abre o arquivo (trunca) e escreve o Cabecalho. false se não abrir.
    [[nodiscard]] bool abrir(const char* caminho, const std::uint8_t sha_exe[32],
                             std::uint64_t base_imagem) noexcept;

    [[nodiscard]] bool aberto() const noexcept { return arq_ != nullptr; }

    // Grava um Reg seguido dos seus n blobs (n deve ser reg.n_blobs_in + reg.n_blobs_out,
    // na ordem: entradas e depois saídas). Thread-safe; faz flush. false em erro de escrita.
    [[nodiscard]] bool grava(const Reg& reg, const BlobRef* blobs, std::size_t n) noexcept;

    void fechar() noexcept;

private:
    std::FILE* arq_ = nullptr;
    std::mutex mtx_;
};

}  // namespace d3priv::trace
