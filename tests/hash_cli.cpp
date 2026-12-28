// CLI of our name hashes, for the differential test against the original.
// Reads "MODE HEX" lines from stdin (MODE = "min" for hash_nome_minusculo or "plain"
// for hash_nome; HEX = bytes of the C string, WITHOUT the terminator, all != 00) and prints
// the hash in 8 hex per line. Empty HEX = empty string.

#include "d3priv/hash_nome.hpp"

#include <cstdint>
#include <cstdio>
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
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::string line;
    while (std::getline(std::cin, line)) {
        const auto sp = line.find(' ');
        const std::string modo = line.substr(0, sp);
        std::string hex = sp == std::string::npos ? std::string{} : line.substr(sp + 1);
        while (!hex.empty() && (hex.back() == '\r' || hex.back() == ' ')) hex.pop_back();
        std::vector<char> s;
        for (std::size_t i = 0; i + 1 < hex.size(); i += 2) {
            const int hi = hexval(hex[i]), lo = hexval(hex[i + 1]);
            if (hi < 0 || lo < 0) break;
            s.push_back(static_cast<char>(hi << 4 | lo));
        }
        s.push_back('\0');
        const std::uint32_t h =
            (modo == "min") ? d3priv::hash_nome_minusculo(s.data()) : d3priv::hash_nome(s.data());
        std::printf("%08x\n", h);
    }
    return 0;
}
