// Generates a SYNTHETIC SEND SEQ trace (msg_gravar, version 2), covering the paths
// of msg_gravar_com: encode ok/error/rollback, special cases A and B (with and without
// space), opcode 0x50 and 0x51 (empty, ok, failure in the middle). Serves to validate the
// orchestrator offline (seq_replay_grav must give 0 differences) and to check that a
// mutation is flagged. sha_exe goes zeroed (synthetic trace).
//
// Usage: seq_synth_grav <saida.bin>
// Compile (from the root): cmake --build <dir> --target seq_synth_grav
#include "d3priv/trace_seq.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

namespace {

namespace tr = d3priv::trace;

constexpr std::uintptr_t kTipoNormal = 0x140999000ull;
constexpr std::uintptr_t kTipoA = 0x141405790ull;  // kTipoExtraA (netmotor.cpp)
constexpr std::uintptr_t kTipoB = 0x1414057f0ull;  // kTipoExtraB
constexpr std::uint32_t kMsgTam = 0x200;

struct Cenario {
    std::uint32_t opcode;
    std::uintptr_t tipo_va;
    std::int32_t enc_r;
    std::uint64_t pos_ini, pos_enc, limite;
    std::uint32_t n;          // msg[8] (cases A/B)
    std::int32_t cnt;         // msg[0xC] (opcode 0x51)
    std::int32_t attr_falha;  // index of the attr that returns 0; -1 = none
    std::int32_t attr_ret;    // return of the attrs that do not fail
};

tr::SeqEvento ev(std::uint8_t tipo, std::uint64_t a, std::uint64_t b, std::uint64_t c,
                 std::uint64_t d = 0) {
    tr::SeqEvento e{};
    e.tipo = tipo;
    e.a = a;
    e.b = b;
    e.c = c;
    e.d = d;
    return e;
}

void escreve(std::ofstream& out, const Cenario& c) {
    std::vector<std::uint8_t> msg(kMsgTam, 0);
    auto p32 = [&](std::size_t off, std::uint32_t v) { std::memcpy(msg.data() + off, &v, 4); };
    p32(4, c.opcode);
    p32(8, c.n);
    p32(0xC, static_cast<std::uint32_t>(c.cnt));

    std::vector<tr::SeqEvento> evs;
    evs.push_back(ev(tr::kEvGMI, c.tipo_va, kMsgTam, 1, 0));  // ret_gmi/tam/nome ignored
    evs.push_back(ev(tr::kEvFRR, c.tipo_va, 0, 0));
    evs.push_back(ev(tr::kEvENC, c.tipo_va, static_cast<std::uint64_t>(c.enc_r), c.pos_enc));

    std::int32_t ret_final;
    std::uint64_t pos_fim;

    if (c.enc_r == 1) {
        const std::uint64_t livres = c.limite / 8 - (c.pos_enc + 7) / 8;
        if (c.tipo_va == kTipoA || c.tipo_va == kTipoB) {
            const std::uint64_t off = (c.tipo_va == kTipoA) ? 0xC : 0x10;
            if (livres < c.n) {
                ret_final = 0;
                pos_fim = c.pos_ini;  // rollback, without WBLOB
            } else {
                const std::uint64_t pw = c.pos_enc + static_cast<std::uint64_t>(c.n) * 8;
                evs.push_back(ev(tr::kEvWBLOB, off, c.n, pw));
                ret_final = 1;
                pos_fim = pw;
            }
        } else if (c.opcode == 0x50) {
            const std::uint64_t pa = c.pos_enc + 40;
            const bool falha = (c.attr_falha == 0);
            evs.push_back(ev(tr::kEvWATTR, 0xC, pa, falha ? 0 : static_cast<std::uint64_t>(c.attr_ret)));
            if (falha) {
                ret_final = 0;
                pos_fim = c.pos_ini;
            } else {
                ret_final = c.attr_ret;
                pos_fim = pa;
            }
        } else if (c.opcode == 0x51) {
            if (c.cnt <= 0) {
                ret_final = 1;
                pos_fim = c.pos_enc;
            } else {
                std::uint64_t pa = c.pos_enc;
                ret_final = 1;
                pos_fim = c.pos_enc;
                for (std::int32_t i = 0; i < c.cnt; i++) {
                    pa += 24;
                    const bool falha = (i == c.attr_falha);
                    evs.push_back(ev(tr::kEvWATTR, static_cast<std::uint64_t>(0x10 * (i + 1)), pa,
                                     falha ? 0 : static_cast<std::uint64_t>(c.attr_ret)));
                    if (falha) {
                        ret_final = 0;
                        pos_fim = c.pos_ini;  // rollback
                        break;
                    }
                    ret_final = c.attr_ret;
                    pos_fim = pa;
                }
            }
        } else {
            ret_final = 1;  // normal type, normal opcode
            pos_fim = c.pos_enc;
        }
    } else if (c.enc_r != 0) {
        ret_final = c.enc_r;
        pos_fim = c.pos_enc;
    } else {
        ret_final = 0;
        pos_fim = c.pos_ini;  // rollback
    }

    tr::SeqReg reg{};
    reg.opcode = c.opcode;
    reg.ret_final = ret_final;
    reg.pos_bits_ini = c.pos_ini;
    reg.pos_bits_fim = pos_fim;
    reg.limite_bits = c.limite;
    reg.n_eventos = static_cast<std::uint32_t>(evs.size());
    reg.msg_tam = kMsgTam;

    out.write(reinterpret_cast<const char*>(&reg), sizeof reg);
    out.write(reinterpret_cast<const char*>(msg.data()), static_cast<std::streamsize>(kMsgTam));
    for (const auto& e : evs) out.write(reinterpret_cast<const char*>(&e), sizeof e);
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "uso: %s <saida.bin>\n", argv[0]);
        return 2;
    }
    std::ofstream out(argv[1], std::ios::binary);
    if (!out) {
        std::fprintf(stderr, "nao consegui criar %s\n", argv[1]);
        return 2;
    }

    tr::SeqCabecalho cab{};
    std::memcpy(cab.magic, "D3SEQ\0\0\0", 8);
    cab.versao = 2;
    cab.base_imagem = 0x140000000ull;
    out.write(reinterpret_cast<const char*>(&cab), sizeof cab);

    long n = 0;
    const std::uint64_t limites_grandes = 1u << 20;  // lots of space
    for (int rep = 0; rep < 500; rep++) {
        const std::uint64_t pi = 64 + static_cast<std::uint64_t>(rep) * 13;
        const std::uint64_t pe = pi + 128 + (rep % 7) * 37;
        // normal encode ok
        escreve(out, {0x10, kTipoNormal, 1, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
        // encode returns code != 0 and != 1 (propagated)
        escreve(out, {0x11, kTipoNormal, 5, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
        // encode returns 0 -> rollback
        escreve(out, {0x12, kTipoNormal, 0, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
        // case A with space
        escreve(out, {0x23, kTipoA, 1, pi, pe, limites_grandes,
                      static_cast<std::uint32_t>(4 + (rep % 9)), 0, -1, 1}); n++;
        // case A without space (short limit)
        escreve(out, {0x24, kTipoA, 1, pi, pe, pe + 8, 64, 0, -1, 1}); n++;
        // case B with space
        escreve(out, {0x30, kTipoB, 1, pi, pe, limites_grandes,
                      static_cast<std::uint32_t>(8 + (rep % 5)), 0, -1, 1}); n++;
        // case B without space
        escreve(out, {0x31, kTipoB, 1, pi, pe, pe + 8, 100, 0, -1, 1}); n++;
        // opcode 0x50 ok
        escreve(out, {0x50, kTipoNormal, 1, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
        // opcode 0x50 attr fails
        escreve(out, {0x50, kTipoNormal, 1, pi, pe, limites_grandes, 0, 0, 0, 1}); n++;
        // opcode 0x51 empty
        escreve(out, {0x51, kTipoNormal, 1, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
        // opcode 0x51 with cnt attributes, all ok
        escreve(out, {0x51, kTipoNormal, 1, pi, pe, limites_grandes, 0, 1 + (rep % 6), -1, 1}); n++;
        // opcode 0x51 fails in the middle
        escreve(out, {0x51, kTipoNormal, 1, pi, pe, limites_grandes, 0, 5, 2, 1}); n++;
        // opcode 0x50 but encode != 1 (does not enter the case; propagates)
        escreve(out, {0x50, kTipoNormal, 7, pi, pe, limites_grandes, 0, 0, -1, 1}); n++;
    }

    std::printf("gerados %ld registros de envio\n", n);
    return 0;
}
