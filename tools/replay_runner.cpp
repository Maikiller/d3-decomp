// Offline replay of a Phase 3b trace (format in include/d3priv/trace.hpp):
// calls OUR d3priv:: with the recorded inputs and compares with what the original
// returned.
//
// Usage: replay_runner <arq.bin> [sha_hex]
// sha_hex (64 hex) = expected SHA-256 of the exe; only checked if the trace has a
// non-zero sha_exe (a synthetic trace records zeros).
// Exit: 0 = no differences; 1 = there are differences; 2 = invalid/truncated/empty trace
// or with a function without adapter (nothing is silently taken as validated), or wrong
// usage; 3 = trace from another exe (sha_exe differs).
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude -I. tools/replay_runner.cpp
//   src/portable/crc32.cpp src/portable/netmsg.cpp
//   src/portable/online_svc.cpp -o /tmp/replay_runner
#include "d3priv/crc32.hpp"
#include "d3priv/netmsg.hpp"
#include "d3priv/online_svc.hpp"
#include "d3priv/trace.hpp"
#include "d3priv/trace_replay.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

namespace {

namespace tr = d3priv::trace;

constexpr long kMaxDifsListadas = 10;
constexpr std::uint32_t kMaxBlob = 64u << 20;  // rejects the absurd tam of a corrupted file

// Result of ONE record. falha=nullptr: return and outputs match.
struct Res {
    const char* falha = nullptr;
    std::uint64_t obtido = 0;  // our return (0 if it was not even called)
};

template <class T>
bool confere(const tr::Contexto& ctx, int de_arg, const T& nosso) {
    std::uint32_t tam = 0;
    const std::uint8_t* b = ctx.blob_por_arg(de_arg, tr::kSaida, &tam);
    return b && tam == sizeof nosso && std::memcmp(b, &nosso, sizeof nosso) == 0;
}

Res roda_crc32(const tr::Reg& reg, tr::Contexto& ctx) {
    std::uint32_t tam = 0;
    const std::uint8_t* b = ctx.blob_por_arg(1, tr::kEntrada, &tam);
    if (!b || tam != reg.args_int[2])
        return {"blob de entrada ausente ou com tamanho errado"};
    const std::uint64_t obtido = d3priv::crc32_update(static_cast<std::uint32_t>(reg.args_int[0]),
                                                      b, tam);
    return {obtido == reg.ret_int ? nullptr : "retorno", obtido};
}

Res roda_msginfo(const tr::Reg& reg, tr::Contexto& ctx) {
    // Same sentinels as trace_synth: an unwritten output also has to match.
    const void* tipo = reinterpret_cast<const void*>(~std::uintptr_t{0});
    std::int32_t tam = -1;
    const char* nome = nullptr;
    const int ret = d3priv::get_message_info(static_cast<int>(reg.args_int[0]), &tipo, &tam, &nome);
    const std::uint64_t obtido = static_cast<std::uint32_t>(ret);

    if ((reg.ret_int != 0) != (ret != 0)) return {"retorno", obtido};
    if (!confere(ctx, 1, tipo)) return {"saida tipo", obtido};
    if (!confere(ctx, 2, tam)) return {"saida tam", obtido};
    if (reg.ret_int != 0) {
        if (!confere(ctx, 3, nome)) return {"saida nome", obtido};
    } else if (ctx.blob_por_arg(3, tr::kSaida, nullptr)) {
        return {"blob de nome inesperado", obtido};
    }
    return {nullptr, obtido};
}

// OnlineService:: scalar getter (arg 0 = this). Off = offset read, only to
// reject a short blob; the compared width comes from the return type of our function.
template <auto Fn, std::uint32_t Off>
Res roda_getter(const tr::Reg& reg, tr::Contexto& ctx) {
    using T = decltype(Fn(nullptr));
    std::uint32_t tam = 0;
    const std::uint8_t* self = ctx.blob_por_arg(0, tr::kEntrada, &tam);
    if (!self || tam < Off + sizeof(T)) return {"blob de this ausente ou curto"};
    const std::uint64_t obtido = Fn(self);
    return {obtido == static_cast<T>(reg.ret_int) ? nullptr : "retorno", obtido};
}

// OnlineService:: predicate. Arg = argument that points to the object read; Tam =
// offset + field width, to reject a short blob. bool returns in AL.
template <auto Fn, std::uint32_t Tam, int Arg>
Res roda_pred(const tr::Reg& reg, tr::Contexto& ctx) {
    std::uint32_t tam = 0;
    const std::uint8_t* obj = ctx.blob_por_arg(Arg, tr::kEntrada, &tam);
    if (!obj || tam < Tam) return {"blob de entrada ausente ou curto"};
    const std::uint64_t obtido = Fn(obj);
    return {obtido == (reg.ret_int & 1) ? nullptr : "retorno", obtido};
}

// Getter that returns a pointer this+off (lea rax,[rcx+off]). Validates the OFFSET:
// (our_ret - self) == (real_ret - real_self). self_real comes from args_int[1] (the
// capturer records it), since ret_int (real) and args_int[0] (normalized) do not match.
template <auto Fn>
Res roda_getter_ptr(const tr::Reg& reg, tr::Contexto& ctx) {
    std::uint32_t tam = 0;
    const std::uint8_t* self = ctx.blob_por_arg(0, tr::kEntrada, &tam);
    if (!self) return {"blob de this ausente"};
    const auto nosso = reinterpret_cast<const std::uint8_t*>(Fn(self));
    const std::uint64_t off_nosso = static_cast<std::uint64_t>(nosso - self);
    const std::uint64_t off_jogo = reg.ret_int - reg.args_int[1];
    return {off_nosso == off_jogo ? nullptr : "offset", off_nosso};
}

// Dispatch table func_rva -> adapter (one per signature).
struct Adaptador {
    std::uint32_t func_rva;
    const char* nome;
    Res (*roda)(const tr::Reg&, tr::Contexto&);
};

constexpr Adaptador kDispatch[] = {
    {0xc24b70, "crc32", roda_crc32},
    {0x8a6e00, "msginfo", roda_msginfo},
    {0x2551a0, "os_party_campo_958", roda_getter<d3priv::os_party_campo_958, 0x958>},
    {0x573040, "os_service_campo_438", roda_getter<d3priv::os_service_campo_438, 0x438>},
    {0x61fa60, "os_party_campo_7f8", roda_getter<d3priv::os_party_campo_7f8, 0x7f8>},
    {0x693640, "os_groups_campo_688", roda_getter<d3priv::os_groups_campo_688, 0x688>},
    {0x7ee8a0, "os_achievements_campo_d0", roda_getter<d3priv::os_achievements_campo_d0, 0xd0>},
    {0x4a2b10, "os_client_campo_164_eq0", roda_pred<d3priv::os_client_campo_164_eq0, 0x168, 0>},
    {0x5ede30, "os_chat_arg_campo_8_eq2", roda_pred<d3priv::os_chat_arg_campo_8_eq2, 0xc, 1>},
    {0x61ef40, "os_party_campo_9e0_ne0", roda_pred<d3priv::os_party_campo_9e0_ne0, 0x9e8, 0>},
    {0x61ef80, "os_party_campo_9f8_ne0", roda_pred<d3priv::os_party_campo_9f8_ne0, 0xa00, 0>},
    {0x61fa50, "os_party_campo_a08_ne0", roda_pred<d3priv::os_party_campo_a08_ne0, 0xa10, 0>},
    {0x6201f0, "os_party_campo_a00_ne0", roda_pred<d3priv::os_party_campo_a00_ne0, 0xa08, 0>},
    {0x56fe10, "os_service_campo_c68", roda_getter<d3priv::os_service_campo_c68, 0xc68>},
    {0x51e660, "os_social_campo_b0_3dw_ne0",
     roda_pred<d3priv::os_social_campo_b0_3dw_ne0, 0xbc, 0>},
    {0x677430, "os_guild_campo_10_eq0_ou_2f8_ne0",
     roda_pred<d3priv::os_guild_campo_10_eq0_ou_2f8_ne0, 0x308, 0>},
    // Batch B: getters that return pointer this+off (validates the offset via args_int[1]).
    {0x616100, "os_party_ptr_a40", roda_getter_ptr<d3priv::os_party_ptr_a40>},
    {0x63a1c0, "os_social_ptr_568", roda_getter_ptr<d3priv::os_social_ptr_568>},
    {0x6b2fc0, "os_store_ptr_2f0", roda_getter_ptr<d3priv::os_store_ptr_2f0>},
};

template <class T>
bool le(std::ifstream& in, T& v) {
    return static_cast<bool>(in.read(reinterpret_cast<char*>(&v), sizeof v));
}

// Exactly 64 hex digits -> 32 bytes.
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

    tr::Cabecalho cab{};
    if (!le(in, cab) || std::memcmp(cab.magic, tr::kMagic, sizeof cab.magic) != 0 ||
        cab.versao != tr::kVersao) {
        std::fprintf(stderr, "%s: cabecalho invalido (magic/versao)\n", argv[1]);
        return 2;
    }

    constexpr std::uint8_t kShaZero[32] = {};
    if (argc == 3 && std::memcmp(cab.sha_exe, kShaZero, sizeof kShaZero) != 0 &&
        std::memcmp(cab.sha_exe, sha_esperado, sizeof sha_esperado) != 0) {
        std::fprintf(stderr, "%s: traco de outro exe (sha_exe do cabecalho=", argv[1]);
        for (const std::uint8_t byte : cab.sha_exe) std::fprintf(stderr, "%02x", byte);
        std::fprintf(stderr, ", esperado=%s)\n", argv[2]);
        return 3;
    }

    long registros = 0, difs = 0, sem_adaptador = 0;
    std::vector<tr::Regiao> blobs;
    while (in.peek() != std::ifstream::traits_type::eof()) {
        tr::Reg reg{};
        if (!le(in, reg)) {
            std::fprintf(stderr, "traco truncado em um Reg (apos %ld registros)\n", registros);
            return 2;
        }
        blobs.resize(static_cast<std::size_t>(reg.n_blobs_in) + reg.n_blobs_out);
        for (tr::Regiao& b : blobs) {
            bool ok = le(in, b.cab) && b.cab.tam <= kMaxBlob;
            if (ok) {
                b.dados.resize(b.cab.tam);
                ok = static_cast<bool>(
                    in.read(reinterpret_cast<char*>(b.dados.data()), b.cab.tam));
            }
            if (!ok) {
                std::fprintf(stderr, "traco truncado/corrompido em um Blob (apos %ld registros)\n",
                             registros);
                return 2;
            }
        }
        registros++;

        const Adaptador* ad = nullptr;
        for (const Adaptador& a : kDispatch)
            if (a.func_rva == reg.func_rva) ad = &a;
        if (!ad) {
            sem_adaptador++;
            continue;
        }

        tr::Contexto ctx(blobs);
        const Res r = ad->roda(reg, ctx);
        if (!r.falha) continue;
        if (difs++ < kMaxDifsListadas)
            std::printf("dif %s seq=%u: %s (gravado=0x%llx nosso=0x%llx)\n", ad->nome, reg.seq,
                        r.falha, static_cast<unsigned long long>(reg.ret_int),
                        static_cast<unsigned long long>(r.obtido));
    }

    if (registros == 0) {
        std::fprintf(stderr, "%s: traco sem registros\n", argv[1]);
        return 2;
    }
    std::printf("%ld diferencas (%ld registros)\n", difs, registros - sem_adaptador);
    if (sem_adaptador) std::printf("%ld registros SEM adaptador (nao validados)\n", sem_adaptador);
    return difs ? 1 : sem_adaptador ? 2 : 0;
}
