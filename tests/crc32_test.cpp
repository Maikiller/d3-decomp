// Teste do nosso CRC-32, fora do jogo. Prova que a lógica é a variante padrão
// (refletida, init 0xFFFFFFFF, xorout 0xFFFFFFFF) com vetores conhecidos e casos
// de borda. A igualdade bit a bit com a função ORIGINAL (0x140c24b70) é fechada
// depois: pela desmontagem do REA e pelo contador do modo "comparar" no jogo.
//
// Compila no host (g++/clang/MSVC), sem dependência do Windows.

#include "d3priv/crc32.hpp"

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <random>
#include <string>
#include <vector>

namespace {
int falhas = 0;
void check(bool ok, const char* what) {
    if (!ok) {
        std::printf("FALHOU: %s\n", what);
        ++falhas;
    }
}
std::uint32_t crc(const std::string& s) {
    return d3priv::crc32(s.data(), s.size());
}
}  // namespace

int main() {
    // Vetores canônicos do CRC-32/ISO-HDLC.
    check(crc("123456789") == 0xCBF43926u, "vetor 123456789");
    check(crc("") == 0x00000000u, "string vazia");
    check(crc("a") == 0xE8B7BE43u, "um caractere");
    check(crc("The quick brown fox jumps over the lazy dog") == 0x414FA339u, "frase");

    // Tamanho 0 devolve a semente; ponteiro nulo com tamanho 0 é seguro.
    check(d3priv::crc32_update(0x12345678u, nullptr, 0) == 0x12345678u, "len 0 preserva semente");
    check(d3priv::crc32(nullptr, 0) == 0x00000000u, "crc de nada = 0");

    // Encadeamento zlib: começa em 0 e passa o retorno de um pedaço como semente
    // do próximo; igual a processar o buffer inteiro de uma vez.
    {
        const std::string all = "abcdefghijklmnopqrstuvwxyz0123456789";
        const std::uint32_t whole = d3priv::crc32_update(0u, all.data(), all.size());
        const std::uint32_t a = d3priv::crc32_update(0u, all.data(), 10);
        const std::uint32_t b = d3priv::crc32_update(a, all.data() + 10, all.size() - 10);
        check(whole == b, "update encadeado == inteiro");
    }

    // Entradas sorteadas: a conveniência bate com um laço de referência independente.
    {
        std::mt19937 rng(12345);
        std::uniform_int_distribution<int> byte(0, 255), size(0, 4096);
        for (int t = 0; t < 2000; ++t) {
            std::vector<unsigned char> buf(static_cast<std::size_t>(size(rng)));
            for (auto& x : buf) x = static_cast<unsigned char>(byte(rng));
            std::uint32_t ref = 0xFFFFFFFFu;
            for (unsigned char x : buf) {
                ref ^= x;
                for (int k = 0; k < 8; ++k) ref = (ref & 1u) ? (0xEDB88320u ^ (ref >> 1)) : (ref >> 1);
            }
            ref ^= 0xFFFFFFFFu;
            if (d3priv::crc32(buf.data(), buf.size()) != ref) {
                check(false, "sorteio diverge da referência");
                break;
            }
        }
    }

    std::printf(falhas ? "crc32_test: %d falha(s)\n" : "crc32_test: OK\n", falhas);
    return falhas ? 1 : 0;
}
