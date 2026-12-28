// Offline replay of a SEND SEQ trace (msg_gravar, version 2 — see
// include/d3priv/trace_seq.hpp): runs OUR msg_gravar_com with stubbed leaves that
// consume the recorded events in order, requiring the same sequence of calls, the
// same return and the same pos_bits. The input msg comes in the record snapshot.
//
// Usage: seq_replay_grav <arq.bin> [sha_hex]
// sha_hex (64 hex) = expected SHA-256 of the exe; only checked if the trace has a non-zero
// sha_exe (a synthetic trace records zeros).
// Exit: 0 = no differences; 1 = there are differences; 2 = invalid/truncated/empty trace or
// wrong usage; 3 = trace from another exe (sha_exe differs).
// Compile (from the root): cmake --build <dir> --target seq_replay_grav
#include "d3priv/netmotor.hpp"
#include "d3priv/trace_seq.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

namespace {

namespace tr = d3priv::trace;

constexpr long kMaxDifsListadas = 10;
constexpr std::uint64_t kMaxMsg = 64u << 20;  // rejects the absurd tam of a corrupted file
constexpr std::size_t kMinMsg = 0x200;
constexpr std::uint64_t kBaseImagem = 0x140000000ull;

struct Estado {
    const std::vector<tr::SeqEvento>* eventos = nullptr;
    std::size_t prox = 0;
    const std::uint8_t* msg = nullptr;  // base of the input msg (for offsets)
    const char* erro = nullptr;
    std::size_t erro_evento = 0;
};
thread_local Estado g_est;

bool exige(bool cond, const char* msg) {
    if (!cond && !g_est.erro) {
        g_est.erro = msg;
        g_est.erro_evento = g_est.prox ? g_est.prox - 1 : 0;
    }
    return cond;
}

const tr::SeqEvento* proximo(tr::EvTipo tipo, const char* msg) {
    if (!exige(g_est.prox < g_est.eventos->size(), "chamada alem do fim dos eventos"))
        return nullptr;
    const tr::SeqEvento& ev = (*g_est.eventos)[g_est.prox++];
    return exige(ev.tipo == tipo, msg) ? &ev : nullptr;
}

std::uint64_t offset_na_msg(const void* p) {
    return reinterpret_cast<std::uintptr_t>(p) - reinterpret_cast<std::uintptr_t>(g_est.msg);
}

int stub_gmi(int /*opcode*/, const void** tipo, std::int32_t* tam, const char** nome) {
    const tr::SeqEvento* ev = proximo(tr::kEvGMI, "esperado GMI");
    if (!ev) return 0;
    *tipo = reinterpret_cast<const void*>(ev->a);
    *tam = static_cast<std::int32_t>(ev->b);
    *nome = reinterpret_cast<const char*>(ev->d);
    return static_cast<int>(ev->c);
}

void* D3_MSABI stub_frr(void* r, const void* tipo, const void* /*extra*/) {
    const tr::SeqEvento* ev = proximo(tr::kEvFRR, "esperado FRR");
    if (ev) exige(ev->a == reinterpret_cast<std::uintptr_t>(tipo), "FRR: tipo diverge");
    return r;
}

int stub_encode(const void* tipo, void* /*msg*/, void* /*field*/, d3priv::BitStream* s) {
    const tr::SeqEvento* ev = proximo(tr::kEvENC, "esperado ENC");
    if (!ev || !exige(ev->a == reinterpret_cast<std::uintptr_t>(tipo), "ENC: tipo diverge"))
        return 1;
    s->pos_bits = ev->c;
    return static_cast<int>(ev->b);
}

void stub_wblob(d3priv::BitStream* s, const std::uint8_t* src, std::uint64_t n_bytes) {
    const tr::SeqEvento* ev = proximo(tr::kEvWBLOB, "esperado WBLOB");
    if (!ev) return;
    if (!exige(ev->a == offset_na_msg(src), "WBLOB: offset diverge") ||
        !exige(ev->b == n_bytes, "WBLOB: n_bytes diverge"))
        return;
    s->pos_bits = ev->c;
}

// On EXIGE failure returns != 0 so the opcode 0x51 loop stops (cnt comes from the msg).
int stub_wattr(d3priv::BitStream* s, const d3priv::AttrVal* v) {
    const tr::SeqEvento* ev = proximo(tr::kEvWATTR, "esperado WATTR");
    if (!ev || !exige(ev->a == offset_na_msg(v), "WATTR: offset diverge")) return 1;
    s->pos_bits = ev->b;
    return static_cast<int>(ev->c);
}

constexpr d3priv::MotorFolhasGravar kStubs{stub_gmi, stub_frr, stub_encode, stub_wblob, stub_wattr};

int D3_MSABI stub_refill(d3priv::BitStream*) { return 1; }

template <class T>
bool le(std::ifstream& in, T& v) {
    return static_cast<bool>(in.read(reinterpret_cast<char*>(&v), sizeof v));
}

bool le_sha(const char* hex, std::uint8_t (&sha)[32]) {
    if (std::strlen(hex) != 64) return false;
    const auto digito = [](char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (int i = 0; i < 32; i++) {
        const int alto = digito(hex[2 * i]), baixo = digito(hex[2 * i + 1]);
        if (alto < 0 || baixo < 0) return false;
        sha[i] = static_cast<std::uint8_t>(alto << 4 | baixo);
    }
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2 && argc != 3) {
        std::fprintf(stderr, "uso: %s <arq.bin> [sha_hex]\n", argv[0]);
        return 2;
    }
    std::uint8_t sha_esperado[32] = {};
    if (argc == 3 && !le_sha(argv[2], sha_esperado)) {
        std::fprintf(stderr, "sha_hex invalido (esperados 64 digitos hex): %s\n", argv[2]);
        return 2;
    }
    std::ifstream in(argv[1], std::ios::binary);
    if (!in) {
        std::fprintf(stderr, "nao consegui abrir %s\n", argv[1]);
        return 2;
    }

    tr::SeqCabecalho cab{};
    if (!le(in, cab) || std::memcmp(cab.magic, "D3SEQ\0\0\0", sizeof cab.magic) != 0 ||
        cab.versao != 2 || cab.base_imagem != kBaseImagem) {
        std::fprintf(stderr, "%s: cabecalho invalido (magic/versao=2/base)\n", argv[1]);
        return 2;
    }

    constexpr std::uint8_t kShaZero[32] = {};
    if (argc == 3 && std::memcmp(cab.sha_exe, kShaZero, sizeof kShaZero) != 0 &&
        std::memcmp(cab.sha_exe, sha_esperado, sizeof sha_esperado) != 0) {
        std::fprintf(stderr, "%s: traco de outro exe\n", argv[1]);
        return 3;
    }

    static const std::uint8_t dados[16] = {};
    static const d3priv::BitStreamVtbl vtbl{nullptr, stub_refill};

    long registros = 0, difs = 0;
    std::vector<tr::SeqEvento> eventos;
    std::vector<std::uint8_t> msg;
    while (in.peek() != std::ifstream::traits_type::eof()) {
        tr::SeqReg reg{};
        if (!le(in, reg)) {
            std::fprintf(stderr, "traco truncado em um SeqReg (apos %ld registros)\n", registros);
            return 2;
        }
        if (reg.msg_tam > kMaxMsg) {
            std::fprintf(stderr, "msg_tam absurdo (apos %ld registros)\n", registros);
            return 2;
        }
        msg.assign(std::max<std::size_t>(reg.msg_tam, kMinMsg), 0);
        if (reg.msg_tam &&
            !in.read(reinterpret_cast<char*>(msg.data()), static_cast<std::streamsize>(reg.msg_tam))) {
            std::fprintf(stderr, "traco truncado na msg de entrada (apos %ld registros)\n", registros);
            return 2;
        }
        eventos.clear();
        for (std::uint32_t i = 0; i < reg.n_eventos; i++) {
            tr::SeqEvento ev{};
            if (!le(in, ev)) {
                std::fprintf(stderr, "traco truncado em um evento (apos %ld registros)\n", registros);
                return 2;
            }
            eventos.push_back(ev);
        }
        registros++;

        g_est = Estado{};
        g_est.eventos = &eventos;
        g_est.msg = msg.data();

        d3priv::BitStream s{&vtbl, dados, reg.limite_bits, reg.pos_bits_ini};
        const int ret = d3priv::msg_gravar_com(kStubs, msg.data(), &s);

        const char* falha = g_est.erro;
        std::size_t falha_evento = g_est.erro_evento;
        if (!falha && g_est.prox != eventos.size()) {
            falha = "sobrou evento nao consumido";
            falha_evento = g_est.prox;
        } else if (!falha && ret != reg.ret_final) {
            falha = "retorno";
        } else if (!falha && s.pos_bits != reg.pos_bits_fim) {
            falha = "pos_bits";
        }
        if (!falha) continue;
        if (difs++ < kMaxDifsListadas)
            std::printf(
                "dif registro=%ld opcode=0x%x: %s (evento %zu; consumidos %zu/%zu; ret gravado=%d "
                "nosso=%d; pos_bits gravado=%llu nosso=%llu)\n",
                registros - 1, reg.opcode, falha, falha_evento, g_est.prox, eventos.size(),
                reg.ret_final, ret, static_cast<unsigned long long>(reg.pos_bits_fim),
                static_cast<unsigned long long>(s.pos_bits));
    }

    if (registros == 0) {
        std::fprintf(stderr, "%s: traco sem registros\n", argv[1]);
        return 2;
    }
    std::printf("%ld registros, %ld diferencas\n", registros, difs);
    return difs ? 1 : 0;
}
