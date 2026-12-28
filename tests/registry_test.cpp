// Test of the registry and the report, on the host. Covers the decision (the three modes, the
// master switch, the SHA and bytes guard) and the writing of the report.

#include "d3priv/config.hpp"
#include "d3priv/registry.hpp"
#include "d3priv/report.hpp"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

namespace {
int falhas = 0;
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FALHOU: %s\n", what); ++falhas; }
}
std::string ler(const std::string& p) {
    std::ifstream f(p);
    std::stringstream s;
    s << f.rdbuf();
    return s.str();
}
}  // namespace

int main() {
    using namespace d3priv;

    // Pure decision, one entry per case (Entry has atomics: cannot be copied or moved).
    struct R { bool armado; Skip motivo; };
    auto caso = [](Mode m, bool geral, bool sha, bool prol) -> R {
        Entry e("f", 0x1000, {0x40, 0x53});
        e.modo = m;
        decide(e, geral, sha, prol);
        return {e.armado, e.motivo};
    };
    check(caso(Mode::original, true, true, true).motivo == Skip::modo_original, "original nao troca");
    check(!caso(Mode::original, true, true, true).armado, "original nao armado");
    check(caso(Mode::nossa, false, true, true).motivo == Skip::geral_desligado, "geral desliga");
    check(caso(Mode::nossa, true, false, true).motivo == Skip::sha_exe, "sha reprova");
    check(caso(Mode::comparar, true, true, false).motivo == Skip::bytes_iniciais, "bytes reprovam");
    check(caso(Mode::nossa, true, true, true).armado, "nossa + tudo ok = armada");
    check(caso(Mode::comparar, true, true, true).armado, "comparar + tudo ok = armada");

    // Registry + ini.
    Registry reg;
    reg.add("crc32", 0x140c24b70ull, {0x57, 0x48, 0x8d, 0x3d});
    reg.add("hashnome", 0x140010000ull, {0x48, 0x89});
    const Config c = load_config(Ini::parse("[funcoes]\ngeral=1\ncrc32=comparar\nhashnome=nossa\n"));
    reg.apply_config(c);
    check(reg.find("crc32")->modo == Mode::comparar, "ini -> modo crc32");
    check(reg.find("hashnome")->modo == Mode::nossa, "ini -> modo hashnome");

    // Bulk decision: SHA ok, prologue ok only for crc32.
    reg.decide_all(c.geral, true, [](const Entry& e) { return e.nome == "crc32"; });
    check(reg.find("crc32")->armado, "crc32 armada");
    check(!reg.find("hashnome")->armado && reg.find("hashnome")->motivo == Skip::bytes_iniciais,
          "hashnome reprovada no prologo");

    // Global SHA rejects everything.
    reg.decide_all(c.geral, false, [](const Entry&) { return true; });
    check(!reg.find("crc32")->armado && reg.find("crc32")->motivo == Skip::sha_exe, "sha global reprova");

    // Report: writes, counts and reads back.
    const std::string path = "registry_report.txt";  // in the test's working directory
    check(report().open(path), "abre relatorio");
    reg.find("crc32")->chamadas.fetch_add(7);
    reg.find("crc32")->diferencas.fetch_add(0);
    report().set_current("crc32");
    report().on_crash("teste");
    reg.decide_all(c.geral, true, [](const Entry&) { return true; });
    reg.dump(report());
    report().close();
    const std::string txt = ler(path);
    check(txt.find("QUEDA") != std::string::npos, "relatorio registra queda");
    check(txt.find("funcao nossa ativa nesta thread: crc32") != std::string::npos, "queda nomeia funcao ativa");
    check(txt.find("chamadas=7") != std::string::npos, "relatorio conta chamadas");

    std::printf(falhas ? "registry_test: %d falha(s)\n" : "registry_test: OK\n", falhas);
    return falhas ? 1 : 0;
}
