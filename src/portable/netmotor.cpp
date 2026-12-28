#include "d3priv/netmotor.hpp"

#include "d3priv/netdesc.hpp"
#include "d3priv/netmsg.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace d3priv {
namespace {

// Two TipoDesc with special handling (extra blob after the body). The binary does
// `cmp r14, [rip+...]`: compares the type with the VALUE at 0x141405398 / 0x1414053a0
// (not with those addresses). Values read from the exe (canonical VAs). See F2-L2f.
constexpr std::uintptr_t kTipoExtraA = 0x141405790ull;  // *(0x141405398)
constexpr std::uintptr_t kTipoExtraB = 0x1414057f0ull;  // *(0x1414053a0)

// free bytes in the stream (limit - position, both in bytes; pos rounds up).
inline std::uint64_t bytes_livres(const BitStream* s) {
    const std::uint64_t pos = (s->pos_bits + 7) >> 3;
    const std::uint64_t lim = s->limite_bits >> 3;
    return lim - pos;
}

// --- real leaves -------------------------------------------------------------

int decode_real(const void* tipo, void* msg, void* campo, BitStream* s) {
    using decode_fn = int(D3_MSABI*)(const void*, void*, void*, BitStream*);
    void* const* vtbl = *reinterpret_cast<void* const* const*>(tipo);
    return reinterpret_cast<decode_fn>(vtbl[0x108 / sizeof(void*)])(tipo, msg, campo, s);
}

int encode_real(const void* tipo, void* msg, void* campo, BitStream* s) {
    using encode_fn = int(D3_MSABI*)(const void*, void*, void*, BitStream*);
    void* const* vtbl = *reinterpret_cast<void* const* const*>(tipo);
    return reinterpret_cast<encode_fn>(vtbl[0x100 / sizeof(void*)])(tipo, msg, campo, s);
}

}  // namespace

const MotorFolhas& motor_folhas_reais() {
    static const MotorFolhas f{get_message_info, field_reader_raiz, decode_real, bits_ler_blob,
                               attr_ler};
    return f;
}

int msg_ler_com(const MotorFolhas& f, int opcode, void* out, int /*a3*/, BitStream* stream) {
    const void* tipo = nullptr;
    std::int32_t tam = 0;
    const char* nome = nullptr;
    if (!f.get_message_info(opcode, &tipo, &tam, &nome)) return 2;

    // Temporary root CampoDesc (stride 0xC0).
    unsigned char campo[0xC0];
    f.field_reader_raiz(campo, tipo, nullptr);

    // Message body via the type's decode (bits -> struct).
    const int r = f.decode(tipo, out, campo, stream);

    auto* msg = static_cast<unsigned char*>(out);
    const std::uint16_t tam16 = static_cast<std::uint16_t>(tam);
    std::memcpy(msg, &tam16, sizeof tam16);  // out[0] = size
    if (r) return r;

    const auto tipo_va = reinterpret_cast<std::uintptr_t>(tipo);

    // Case A: extra blob of msg[8] bytes at msg+0xC.
    if (tipo_va == kTipoExtraA) {
        std::uint32_t n = 0;
        std::memcpy(&n, msg + 8, sizeof n);
        const std::uint32_t total = static_cast<std::uint32_t>(tam16) + n;
        const std::uint16_t novo = static_cast<std::uint16_t>(total);
        std::memcpy(msg, &novo, sizeof novo);
        if (total > 0x8000) return 2;
        if (bytes_livres(stream) < n) return 2;
        return f.bits_ler_blob(stream, msg + 0xC, n);
    }

    // Case B: adjusts msg[0] (round-trip copy, faithful to the original) and reads blob at msg+0x10.
    if (tipo_va == kTipoExtraB) {
        unsigned char tmp[0x10];
        std::memcpy(tmp, msg, sizeof tmp);
        std::uint16_t w = 0;
        std::uint32_t d8 = 0;
        std::memcpy(&w, tmp, sizeof w);
        std::memcpy(&d8, tmp + 8, sizeof d8);
        const std::uint32_t total = static_cast<std::uint32_t>(w) + d8;
        const std::uint16_t novo = static_cast<std::uint16_t>(total);
        std::memcpy(tmp, &novo, sizeof novo);
        std::memcpy(msg, tmp, sizeof tmp);
        if (total > 0x8000) return 2;
        if (bytes_livres(stream) < d8) return 2;
        return f.bits_ler_blob(stream, msg + 0x10, d8);
    }

    // Opcode 0x50: one attribute at msg+0xC.
    if (opcode == 0x50) {
        return f.attr_ler(stream, reinterpret_cast<AttrVal*>(msg + 0xC));
    }

    // Opcode 0x51: array of msg[0xC] attributes of 0x10 bytes starting at msg+0x10.
    if (opcode == 0x51) {
        std::int32_t n = 0;
        std::memcpy(&n, msg + 0xC, sizeof n);
        for (std::int32_t i = 0; i < n; ++i) {
            const int e = f.attr_ler(
                stream, reinterpret_cast<AttrVal*>(msg + static_cast<std::size_t>(i + 1) * 0x10));
            if (e) return e;
        }
    }
    return 0;
}

int D3_MSABI msg_ler(int opcode, void* out, int a3_ignorado, BitStream* stream) {
    return msg_ler_com(motor_folhas_reais(), opcode, out, a3_ignorado, stream);
}

const MotorFolhasGravar& motor_folhas_gravar_reais() {
    static const MotorFolhasGravar f{get_message_info, field_reader_raiz, encode_real,
                                     bits_gravar_blob, attr_gravar};
    return f;
}

int msg_gravar_com(const MotorFolhasGravar& f, void* msg_in, BitStream* stream) {
    auto* msg = static_cast<unsigned char*>(msg_in);

    std::int32_t opcode = 0;
    std::memcpy(&opcode, msg + 4, sizeof opcode);  // opcode = msg[+4]

    const void* tipo = nullptr;
    std::int32_t tam = 0;
    const char* nome = nullptr;
    f.get_message_info(opcode, &tipo, &tam, &nome);  // original does not test the return
    (void)tam;

    const std::uint64_t pos_inicial = stream->pos_bits;  // saved for rollback (r15)

    // Temporary root CampoDesc (stride 0xC0).
    unsigned char campo[0xC0];
    f.field_reader_raiz(campo, tipo, nullptr);

    // Message body via the type's encode (struct -> bits).
    int r = f.encode(tipo, msg, campo, stream);

    // Special cases only when encode returns exactly 1.
    if (r == 1) {
        const auto tipo_va = reinterpret_cast<std::uintptr_t>(tipo);

        // Case A: blob of msg[8] bytes starting at msg+0xC.
        if (tipo_va == kTipoExtraA) {
            std::uint32_t n = 0;
            std::memcpy(&n, msg + 8, sizeof n);
            if (bytes_livres(stream) < n) {
                stream->pos_bits = pos_inicial;  // rollback
                return 0;
            }
            f.bits_gravar_blob(stream, msg + 0xC, n);
            return 1;  // the blob's ret is ignored by the original
        }

        // Case B: local copy of 16 bytes (faithful), n = copy[8], blob at msg+0x10.
        if (tipo_va == kTipoExtraB) {
            unsigned char tmp[0x10];
            std::memcpy(tmp, msg, sizeof tmp);
            std::uint32_t n = 0;
            std::memcpy(&n, tmp + 8, sizeof n);
            if (bytes_livres(stream) < n) {
                stream->pos_bits = pos_inicial;
                return 0;
            }
            f.bits_gravar_blob(stream, msg + 0x10, n);
            return 1;
        }

        // Opcode 0x50: one attribute at msg+0xC.
        if (opcode == 0x50) {
            r = f.attr_gravar(stream, reinterpret_cast<const AttrVal*>(msg + 0xC));
            if (r == 0) {
                stream->pos_bits = pos_inicial;
                return 0;
            }
            return r;
        }

        // Opcode 0x51: array of msg[0xC] attributes of 0x10 bytes starting at msg+0x10.
        if (opcode == 0x51) {
            std::int32_t cnt = 0;
            std::memcpy(&cnt, msg + 0xC, sizeof cnt);
            if (cnt <= 0) return 1;
            for (std::int32_t i = 0; i < cnt; ++i) {
                r = f.attr_gravar(stream, reinterpret_cast<const AttrVal*>(
                                              msg + static_cast<std::size_t>(i + 1) * 0x10));
                if (r == 0) {
                    stream->pos_bits = pos_inicial;
                    return 0;
                }
            }
            return r;  // return of the last attribute (!= 0)
        }

        return 1;  // normal type, normal opcode
    }

    // encode != 1
    if (r != 0) return r;
    stream->pos_bits = pos_inicial;  // rollback
    return 0;
}

int D3_MSABI msg_gravar(void* msg, BitStream* stream) {
    return msg_gravar_com(motor_folhas_gravar_reais(), msg, stream);
}

}  // namespace d3priv
