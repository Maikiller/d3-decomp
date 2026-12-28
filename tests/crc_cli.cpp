// CLI do nosso CRC-32, para o teste diferencial contra a função original.
// Lê linhas "SEEDHEX DATAHEX" de stdin e imprime, por linha, o CRC em 8 hex.
// DATAHEX vazio = buffer de tamanho 0. Assim o harness em Python compara a
// NOSSA implementação (este binário, compilado do mesmo crc32.cpp) com a função
// real do exe rodada no Unicorn.

#include "d3priv/crc32.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {
int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
std::vector<unsigned char> unhex(const std::string& s) {
    std::vector<unsigned char> v;
    v.reserve(s.size() / 2);
    for (std::size_t i = 0; i + 1 < s.size(); i += 2) {
        const int hi = hexval(s[i]), lo = hexval(s[i + 1]);
        if (hi < 0 || lo < 0) break;
        v.push_back(static_cast<unsigned char>(hi << 4 | lo));
    }
    return v;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::string line;
    while (std::getline(std::cin, line)) {  // linha de qualquer tamanho (blocos grandes)
        const auto sp = line.find(' ');
        const std::string seedhex = line.substr(0, sp);
        std::string datahex = sp == std::string::npos ? std::string{} : line.substr(sp + 1);
        while (!datahex.empty() && (datahex.back() == '\r' || datahex.back() == ' '))
            datahex.pop_back();
        const std::uint32_t seed = static_cast<std::uint32_t>(std::strtoul(seedhex.c_str(), nullptr, 16));
        const std::vector<unsigned char> data = unhex(datahex);
        std::printf("%08x\n", d3priv::crc32_update(seed, data.data(), data.size()));
    }
    return 0;
}
