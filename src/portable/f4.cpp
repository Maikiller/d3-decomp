// F4 — armazenamento do registro global (ver include/d3priv/f4.hpp).
#include "d3priv/f4.hpp"

namespace d3priv {

std::vector<F4Entry>& f4_registro() {
    static std::vector<F4Entry> r;
    return r;
}

void f4_add(std::uint64_t va, const char* nome, int sig, void* reimpl) {
    f4_registro().push_back({va, nome, sig, reimpl});
}

}  // namespace d3priv
