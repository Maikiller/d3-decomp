#include "d3priv/trace_writer.hpp"

#include <cstring>

namespace d3priv::trace {

bool Writer::abrir(const char* caminho, const std::uint8_t sha_exe[32],
                   std::uint64_t base_imagem) noexcept {
    std::lock_guard<std::mutex> lk(mtx_);
    if (arq_) return false;  // already open
    arq_ = std::fopen(caminho, "wb");
    if (!arq_) return false;

    Cabecalho cab{};
    std::memcpy(cab.magic, kMagic, sizeof cab.magic);
    cab.versao = kVersao;
    cab.reservado = 0;
    if (sha_exe)
        std::memcpy(cab.sha_exe, sha_exe, sizeof cab.sha_exe);
    cab.base_imagem = base_imagem;
    cab.t_inicio_ms = 0;

    if (std::fwrite(&cab, sizeof cab, 1, arq_) != 1) {
        std::fclose(arq_);
        arq_ = nullptr;
        return false;
    }
    std::fflush(arq_);
    return true;
}

bool Writer::grava(const Reg& reg, const BlobRef* blobs, std::size_t n) noexcept {
    std::lock_guard<std::mutex> lk(mtx_);
    if (!arq_) return false;

    if (std::fwrite(&reg, sizeof reg, 1, arq_) != 1) return false;
    for (std::size_t i = 0; i < n; i++) {
        if (std::fwrite(&blobs[i].meta, sizeof(Blob), 1, arq_) != 1) return false;
        if (blobs[i].meta.tam) {
            if (std::fwrite(blobs[i].dados, 1, blobs[i].meta.tam, arq_) != blobs[i].meta.tam)
                return false;
        }
    }
    std::fflush(arq_);
    return true;
}

void Writer::fechar() noexcept {
    std::lock_guard<std::mutex> lk(mtx_);
    if (arq_) {
        std::fclose(arq_);
        arq_ = nullptr;
    }
}

}  // namespace d3priv::trace
