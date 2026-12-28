#pragma once

// Formato do arquivo de traço da Fase 3b (captura-e-reproduz).
//
// A DLL, no jogo, OBSERVA a função original: grava um Cabecalho uma vez e, por
// chamada, um Reg seguido dos seus Blobs (regiões de memória). Depois, offline no
// Linux, o replay_runner lê o arquivo, restaura os blobs de ENTRADA, chama a nossa
// d3priv:: e compara retorno + blobs de SAÍDA byte-a-byte contra o gravado.
//
// Tudo little-endian (x64). Estruturas empacotadas: o layout no disco é o layout em
// memória. O arquivo é: Cabecalho, depois N× (Reg, n_blobs_in+n_blobs_out × (Blob +
// tam bytes)). Append-only; cada Reg é autocontido (dá para ler em streaming).

#include <cstdint>

namespace d3priv::trace {

inline constexpr char kMagic[8] = {'D', '3', 'T', 'R', 'A', 'C', 'E', '\0'};
inline constexpr std::uint32_t kVersao = 1;
inline constexpr std::uint64_t kBaseImagem = 0x140000000ull;

// quando: em que momento o blob foi lido.
enum Quando : std::uint8_t { kEntrada = 0, kSaida = 1 };

#pragma pack(push, 1)

// Uma vez, no início do arquivo.
struct Cabecalho {
    char magic[8];              // "D3TRACE\0"
    std::uint32_t versao;       // kVersao
    std::uint32_t reservado;    // 0
    std::uint8_t sha_exe[32];   // SHA-256 do exe; guarda contra traço de outro build
    std::uint64_t base_imagem;  // kBaseImagem (0x140000000)
    std::uint64_t t_inicio_ms;  // epoch em ms (informativo)
};

// Um por chamada capturada. Seguido de (n_blobs_in + n_blobs_out) blobs.
struct Reg {
    std::uint32_t func_rva;     // endereço da função − base_imagem
    std::uint32_t seq;          // sequência por função (0,1,2,…)
    std::uint64_t args_int[4];  // rcx, rdx, r8, r9 na entrada
    std::uint64_t args_xmm[4];  // xmm0..3 (64 bits baixos) na entrada
    std::uint64_t pilha[6];     // 5º+ argumentos de pilha (shadow space já descontado)
    std::uint64_t ret_int;      // rax após a original
    std::uint64_t ret_xmm;      // xmm0 (64 bits baixos) após a original
    std::uint16_t n_blobs_in;   // nº de blobs de entrada
    std::uint16_t n_blobs_out;  // nº de blobs de saída
    std::uint32_t reservado;    // 0
};

// Precede cada região de memória. Logo após este cabeçalho vêm `tam` bytes.
struct Blob {
    std::uint64_t va;        // endereço virtual de origem no processo do jogo
    std::uint32_t tam;       // tamanho em bytes
    std::uint8_t quando;     // Quando (kEntrada / kSaida)
    std::uint8_t de_arg;     // índice do arg de onde veio o ponteiro (informativo; 0xFF = fixo)
    std::uint16_t reservado; // 0
};

#pragma pack(pop)

static_assert(sizeof(Cabecalho) == 64, "Cabecalho deve ter 64 bytes");
static_assert(sizeof(Reg) == 144, "Reg deve ter 144 bytes");
static_assert(sizeof(Blob) == 16, "Blob deve ter 16 bytes");

}  // namespace d3priv::trace
