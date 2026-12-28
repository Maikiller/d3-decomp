#pragma once

// Phase 0 function registry: each original function we can swap, the mode
// chosen in the ini, the guard (exe SHA + initial bytes) and the counts. The
// DECISION (swap or not) is pure and testable here; applying the patch in memory
// stays on the Windows side (src/win/installer.cpp).

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "d3priv/config.hpp"

namespace d3priv {

class Report;

// Why a function was not swapped.
enum class Skip {
    nenhum,            // swapped
    modo_original,     // the ini said to keep the original
    geral_desligado,   // master switch = 0
    sha_exe,           // the exe SHA-256 does not match
    bytes_iniciais,    // the bytes at the start of the function do not match
};
[[nodiscard]] const char* skip_name(Skip s) noexcept;

struct Entry {
    std::string nome;
    std::uint64_t va;                    // expected absolute address (ImageBase + RVA)
    std::vector<std::uint8_t> prologo;   // expected initial bytes (guard against a different exe)
    Mode modo = Mode::original;
    bool armado = false;                 // decision result: patch applied?
    Skip motivo = Skip::modo_original;
    std::atomic<std::uint64_t> chamadas{0};
    std::atomic<std::uint64_t> diferencas{0};     // compare mode only
    std::atomic<std::uint64_t> nao_comparadas{0};  // compare: skipped (null/overlap/>4 KiB)

    Entry(std::string n, std::uint64_t v, std::vector<std::uint8_t> p)
        : nome(std::move(n)), va(v), prologo(std::move(p)) {}
};

// Pure decision. Fills mode/armed/reason. Precedence: original < master < sha < prologue.
void decide(Entry& e, bool geral, bool sha_ok, bool prologo_ok) noexcept;

class Registry {
public:
    Entry& add(std::string nome, std::uint64_t va, std::vector<std::uint8_t> prologo);
    void apply_config(const Config& c);  // copies the ini mode to each entry (absent = original)

    // Decides all. sha_ok is global; prologo_ok(e) is checked per entry (on Windows,
    // reading the module memory; in tests, any callback).
    template <class CheckProlog>
    void decide_all(bool geral, bool sha_ok, CheckProlog&& prologo_ok) {
        for (auto& up : entries_) decide(*up, geral, sha_ok, prologo_ok(*up));
    }

    [[nodiscard]] const std::vector<std::unique_ptr<Entry>>& entries() const noexcept { return entries_; }
    [[nodiscard]] Entry* find(const std::string& nome) noexcept;
    void dump(Report& r) const;  // writes the summary to the report

private:
    std::vector<std::unique_ptr<Entry>> entries_;
};

}  // namespace d3priv
