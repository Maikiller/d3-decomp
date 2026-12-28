// Host test of the name hashes: consistency of the logic against an independent
// reference and the case edges. Bit-for-bit equality with the real functions
// (0x14017da10, 0x140189aa0) is in the differential (hash_vs_original.py).

#include "d3priv/hash_nome.hpp"

#include <cstdint>
#include <cstdio>
#include <string>

namespace {
int falhas = 0;
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FALHOU: %s\n", what); ++falhas; }
}

// Independent references (uint32 wraps around; signed byte).
std::uint32_t ref_plain(const std::string& s) {
    std::uint32_t h = 0;
    for (char c : s) h = h * 33u + static_cast<std::uint32_t>(static_cast<std::int8_t>(c));
    return h;
}
std::uint32_t ref_min(const std::string& s) {
    std::uint32_t h = 0;
    for (char c : s) {
        unsigned char u = static_cast<unsigned char>(c);
        if (u >= 'A' && u <= 'Z') u = static_cast<unsigned char>(u + 0x20);
        h = h * 33u + static_cast<std::uint32_t>(static_cast<std::int8_t>(u));
    }
    return h;
}
}  // namespace

int main() {
    using d3priv::hash_nome;
    using d3priv::hash_nome_minusculo;

    check(hash_nome("") == 0 && hash_nome_minusculo("") == 0, "vazio = 0");

    // Case edges: only A–Z change; @ [ ` { around them do not.
    for (const char* s : {"@", "A", "Z", "[", "`", "a", "z", "{", "HP_leftWeapon",
                          "HP_rightWeapon", "Hello World 123", "aAzZ@`[{"}) {
        check(hash_nome(s) == ref_plain(s), "hash_nome casa com referencia");
        check(hash_nome_minusculo(s) == ref_min(s), "hash_nome_minusculo casa com referencia");
    }

    // Upper and lower case give the SAME hash only in lowercase mode.
    check(hash_nome_minusculo("ABC") == hash_nome_minusculo("abc"), "minusculo: ABC==abc");
    check(hash_nome("ABC") != hash_nome("abc"), "plain: ABC!=abc");
    check(hash_nome_minusculo("A") != hash_nome_minusculo("@"), "minusculo nao mexe em @");

    // Byte >= 0x80 enters signed (negative); both treat it the same (it is not A–Z).
    check(hash_nome("\x80\xff") == hash_nome_minusculo("\x80\xff"), "bytes altos iguais nos dois");
    check(hash_nome("\x80") == static_cast<std::uint32_t>(static_cast<std::int8_t>(0x80)),
          "um byte alto = sign-extend");

    std::printf(falhas ? "hash_test: %d falha(s)\n" : "hash_test: OK\n", falhas);
    return falhas ? 1 : 0;
}
