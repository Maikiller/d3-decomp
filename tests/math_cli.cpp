// CLI of the math functions, for the differential against the originals.
// Reads lines from stdin; floats come as 8 hex (the IEEE-754 bits, to preserve
// NaN/denormals). Prints the output bits in 8 hex per value.
//   dot      A0 A1 A2 A3 B0 B1 B2 B3            -> RET OUT0 OUT1 OUT2 OUT3
//   nlerp    T  A0 A1 A2 A3 B0 B1 B2 B3         -> OUT0 OUT1 OUT2 OUT3
//   mat2quat M0 M1 M2 M3 M4 M5 M6 M7 M8         -> OUT0 OUT1 OUT2 OUT3

#include "d3priv/math_anim.hpp"

#include <bit>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
float rd(const std::string& h) { return std::bit_cast<float>(static_cast<std::uint32_t>(std::stoul(h, nullptr, 16))); }
void pr(float f) { std::printf("%08x ", std::bit_cast<std::uint32_t>(f)); }
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream is(line);
        std::string cmd;
        if (!(is >> cmd)) continue;
        std::vector<std::string> tok;
        for (std::string w; is >> w;) tok.push_back(w);

        if (cmd == "dot" && tok.size() >= 8) {
            float a[4] = {rd(tok[0]), rd(tok[1]), rd(tok[2]), rd(tok[3])};
            float b[4] = {rd(tok[4]), rd(tok[5]), rd(tok[6]), rd(tok[7])};
            float out[4];
            const float ret = d3priv::quat_dot_sinal(a, b, out);
            pr(ret); pr(out[0]); pr(out[1]); pr(out[2]); pr(out[3]);
            std::printf("\n");
        } else if (cmd == "nlerp" && tok.size() >= 9) {
            const float t = rd(tok[0]);
            float a[4] = {rd(tok[1]), rd(tok[2]), rd(tok[3]), rd(tok[4])};
            float b[4] = {rd(tok[5]), rd(tok[6]), rd(tok[7]), rd(tok[8])};
            float out[4];
            d3priv::quat_nlerp(a, b, t, out);
            pr(out[0]); pr(out[1]); pr(out[2]); pr(out[3]);
            std::printf("\n");
        } else if (cmd == "mat2quat" && tok.size() >= 9) {
            float m[9];
            for (int i = 0; i < 9; ++i) m[i] = rd(tok[i]);
            float out[4];
            d3priv::matriz_para_quaternion(out, m);
            pr(out[0]); pr(out[1]); pr(out[2]); pr(out[3]);
            std::printf("\n");
        } else {
            std::printf("?\n");
        }
    }
    return 0;
}
