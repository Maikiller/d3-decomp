// Generates a synthetic SEQ trace (format in include/d3priv/trace_seq.hpp) that walks the
// paths of msg_ler (src/portable/netmotor.cpp). Consumed by tools/seq_replay.cpp.
// Does not need the exe: the events are written from the expected logic of the engine.
//
// Usage: seq_synth <saida.bin>
// Compile (from the root): cmake --build <dir> --target seq_synth
#include "d3priv/trace_seq.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>
#include <vector>

namespace {

namespace tr = d3priv::trace;

constexpr int kRodadas = 500;
constexpr std::uint64_t kBaseImagem = 0x140000000ull;
constexpr std::uint64_t kTipoNeutro = 0x140aa0000ull;
constexpr std::uint64_t kTipoExtraA = 0x141405790ull;  // *(0x141405398), same as netmotor.cpp
constexpr std::uint64_t kTipoExtraB = 0x1414057f0ull;  // *(0x1414053a0)
constexpr std::uint64_t kNomeVa = 0x140fc6eadull;
constexpr std::uint32_t kTam = 0x40;
constexpr std::uint32_t kMaxBlob = 0x8000 - kTam;  // total = tam + n <= 0x8000
constexpr int kMaxAtributos = 16;

struct Registro {
    tr::SeqReg reg{};
    std::vector<tr::SeqEvento> eventos;
    std::vector<std::uint8_t> snapshot;  // goes right after the DEC event

    void evento(tr::EvTipo tipo, std::uint64_t a, std::uint64_t b = 0, std::uint64_t c = 0,
                std::uint64_t d = 0) {
        tr::SeqEvento ev{};
        ev.tipo = tipo;
        ev.a = a;
        ev.b = b;
        ev.c = c;
        ev.d = d;
        eventos.push_back(ev);
    }

    // GMI + FRR + DEC, the common start; pos_bits_fim = position after decode.
    void corpo(std::uint64_t tipo, int r, std::uint64_t pos_pos) {
        evento(tr::kEvGMI, tipo, kTam, 1, kNomeVa);
        evento(tr::kEvFRR, tipo);
        evento(tr::kEvDEC, tipo, static_cast<std::uint32_t>(r), pos_pos, snapshot.size());
        reg.ret_final = r;
        reg.pos_bits_fim = pos_pos;
        reg.limite_bits = pos_pos + 8 * 0x10000;
    }

    // Leaves after decode: the stream position advances from the last one.
    void blob(std::uint64_t off, std::uint32_t n, int ret) {
        reg.pos_bits_fim += 8ull * n;
        evento(tr::kEvBLOB, off, n, reg.pos_bits_fim, static_cast<std::uint32_t>(ret));
        reg.ret_final = ret;
    }

    void attr(std::uint64_t off, std::uint64_t n_bits, int ret) {
        reg.pos_bits_fim += n_bits;
        evento(tr::kEvATTR, off, reg.pos_bits_fim, static_cast<std::uint32_t>(ret));
        reg.ret_final = ret;
    }

    // limite_bits with exactly `livres` bytes after the (rounded) position of decode.
    void limita(std::uint64_t livres) {
        reg.limite_bits = (((reg.pos_bits_fim + 7) >> 3) + livres) * 8;
    }

    template <class T>
    void poe(std::size_t off, T v) {
        std::memcpy(snapshot.data() + off, &v, sizeof v);
    }

    bool grava(std::ofstream& f) {
        reg.n_eventos = static_cast<std::uint32_t>(eventos.size());
        f.write(reinterpret_cast<const char*>(&reg), sizeof reg);
        for (const tr::SeqEvento& ev : eventos) {
            f.write(reinterpret_cast<const char*>(&ev), sizeof ev);
            if (ev.tipo == tr::kEvDEC)
                f.write(reinterpret_cast<const char*>(snapshot.data()),
                        static_cast<std::streamsize>(snapshot.size()));
        }
        return static_cast<bool>(f);
    }
};

enum Caminho {
    kPrincipal,
    kSemTipo,
    kDecodeFalha,
    kExtraA,
    kExtraB,
    kOp50,
    kOp51,
    kExtraAGrande,  // total > 0x8000
    kExtraBGrande,
    kExtraASemEspaco,  // stream without n free bytes
    kExtraBSemEspaco,
    kExtraAErro,  // bits_ler_blob returns != 0
    kExtraBErro,
    kOp50Erro,  // attr_ler returns != 0
    kOp51Erro,  // stops at the first attribute that fails
    kNumCaminhos,
};

Registro monta(Caminho c, std::mt19937& rng) {
    Registro x;
    x.snapshot.assign(kTam, 0);
    x.reg.pos_bits_ini = rng() % 100000;
    const std::uint64_t pos = x.reg.pos_bits_ini + 1 + rng() % 4096;
    const std::uint32_t opcode = 1 + rng() % 0x4f;  // no special handling
    x.reg.opcode = opcode;
    const std::uint32_t n = rng() % (kMaxBlob + 1);

    switch (c) {
        case kPrincipal:
            for (auto& b : x.snapshot) b = static_cast<std::uint8_t>(rng());
            x.corpo(kTipoNeutro, 0, pos);
            break;
        case kSemTipo:
            x.evento(tr::kEvGMI, 0, 0, 0, 0);
            x.reg.ret_final = 2;
            x.reg.pos_bits_fim = x.reg.pos_bits_ini;
            x.reg.limite_bits = x.reg.pos_bits_ini + 8 * 0x10000;
            break;
        case kDecodeFalha:
            x.corpo(kTipoNeutro, 1 + static_cast<int>(rng() % 5), pos);
            break;
        case kExtraA:
        case kExtraAErro:
        case kExtraAGrande:
        case kExtraASemEspaco:
        case kExtraB:
        case kExtraBErro:
        case kExtraBGrande:
        case kExtraBSemEspaco: {
            const bool a = c == kExtraA || c == kExtraAErro || c == kExtraAGrande ||
                           c == kExtraASemEspaco;
            const bool grande = c == kExtraAGrande || c == kExtraBGrande;
            const bool sem_espaco = c == kExtraASemEspaco || c == kExtraBSemEspaco;
            const std::uint32_t nn = grande       ? kMaxBlob + 1 + rng() % 0x10000
                                     : sem_espaco ? 1 + n % kMaxBlob
                                                  : n;
            // Case B: msg[0] from decode is overwritten by the engine with tam before being read.
            if (!a) x.poe<std::uint16_t>(0, static_cast<std::uint16_t>(rng()));
            x.poe<std::uint32_t>(8, nn);
            x.corpo(a ? kTipoExtraA : kTipoExtraB, 0, pos);
            if (grande) {
                x.limita(nn);  // fits in the stream: the 2 comes only from total
                x.reg.ret_final = 2;
            } else if (sem_espaco) {
                x.limita(rng() % nn);
                x.reg.ret_final = 2;
            } else {
                x.limita(nn + (rng() % 2 ? rng() % 16 : 0));  // includes the exact limit
                const bool erro = c == kExtraAErro || c == kExtraBErro;
                x.blob(a ? 0xC : 0x10, nn, erro ? 1 + static_cast<int>(rng() % 5) : 0);
            }
            break;
        }
        case kOp50:
        case kOp50Erro:
            x.reg.opcode = 0x50;
            x.corpo(kTipoNeutro, 0, pos);
            x.attr(0xC, 1 + rng() % 64, c == kOp50Erro ? 1 + static_cast<int>(rng() % 2) : 0);
            break;
        case kOp51:
        case kOp51Erro: {
            x.reg.opcode = 0x51;
            const bool erro = c == kOp51Erro;
            const int k = static_cast<int>(erro ? 1 + rng() % kMaxAtributos
                                                : rng() % (kMaxAtributos + 1));
            const int falha = erro ? 1 + static_cast<int>(rng() % k) : 0;  // 1..k
            x.poe<std::int32_t>(0xC, k);
            x.corpo(kTipoNeutro, 0, pos);
            const int chamados = erro ? falha : k;
            for (int i = 1; i <= chamados; i++)
                x.attr(static_cast<std::uint64_t>(i) * 0x10, 1 + rng() % 64,
                       i == falha ? 1 + static_cast<int>(rng() % 2) : 0);
            break;
        }
        case kNumCaminhos:
            break;
    }
    return x;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "uso: %s <saida.bin>\n", argv[0]);
        return 2;
    }
    std::ofstream f(argv[1], std::ios::binary | std::ios::trunc);
    if (!f) {
        std::fprintf(stderr, "nao consegui criar %s\n", argv[1]);
        return 2;
    }

    tr::SeqCabecalho cab{};  // sha_exe zeroed: synthetic trace
    std::memcpy(cab.magic, "D3SEQ\0\0\0", sizeof cab.magic);
    cab.versao = 1;
    cab.base_imagem = kBaseImagem;
    f.write(reinterpret_cast<const char*>(&cab), sizeof cab);

    std::mt19937 rng(7);
    long gravados = 0;
    for (int i = 0; i < kRodadas; i++) {
        for (int c = 0; c < kNumCaminhos; c++) {
            if (!monta(static_cast<Caminho>(c), rng).grava(f)) {
                std::fprintf(stderr, "erro de escrita em %s\n", argv[1]);
                return 2;
            }
            gravados++;
        }
    }
    f.close();
    if (!f) {
        std::fprintf(stderr, "erro de escrita em %s\n", argv[1]);
        return 2;
    }
    std::printf("%ld registros gravados em %s\n", gravados, argv[1]);
    return 0;
}
