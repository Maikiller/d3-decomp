// Teste de host dos hashes de nome: consistência da lógica contra uma referência
// independente e as bordas de caixa. A igualdade bit a bit com as funções reais
// (0x14017da10, 0x140189aa0) fica no diferencial (hash_vs_original.py).

#include "d3priv/hash_nome.hpp"

#include <cstdint>
#include <cstdio>
#include <string>

namespace {
int falhas = 0;
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FALHOU: %s\n", what); ++falhas; }
}

// Referências independentes (uint32 dá a volta; byte com sinal).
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

    // Bordas de caixa: só A–Z muda; @ [ ` { ao redor não.
    for (const char* s : {"@", "A", "Z", "[", "`", "a", "z", "{", "HP_leftWeapon",
                          "HP_rightWeapon", "Hello World 123", "aAzZ@`[{"}) {
        check(hash_nome(s) == ref_plain(s), "hash_nome casa com referencia");
        check(hash_nome_minusculo(s) == ref_min(s), "hash_nome_minusculo casa com referencia");
    }

    // Maiúsculo e minúsculo dão o MESMO hash só no modo minúsculo.
    check(hash_nome_minusculo("ABC") == hash_nome_minusculo("abc"), "minusculo: ABC==abc");
    check(hash_nome("ABC") != hash_nome("abc"), "plain: ABC!=abc");
    check(hash_nome_minusculo("A") != hash_nome_minusculo("@"), "minusculo nao mexe em @");

    // Byte >= 0x80 entra com sinal (negativo); as duas tratam igual (não é A–Z).
    check(hash_nome("\x80\xff") == hash_nome_minusculo("\x80\xff"), "bytes altos iguais nos dois");
    check(hash_nome("\x80") == static_cast<std::uint32_t>(static_cast<std::int8_t>(0x80)),
          "um byte alto = sign-extend");

    std::printf(falhas ? "hash_test: %d falha(s)\n" : "hash_test: OK\n", falhas);
    return falhas ? 1 : 0;
}
