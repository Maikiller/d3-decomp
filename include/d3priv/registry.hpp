#pragma once

// Registro de funções da Fase 0: cada função original que podemos trocar, o modo
// escolhido no ini, a guarda (SHA do exe + bytes iniciais) e as contagens. A
// DECISÃO (trocar ou não) é pura e testável aqui; a aplicação do patch em memória
// fica no lado Windows (src/win/installer.cpp).

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "d3priv/config.hpp"

namespace d3priv {

class Report;

// Por que uma função não foi trocada.
enum class Skip {
    nenhum,            // trocada
    modo_original,     // o ini mandou deixar a original
    geral_desligado,   // interruptor geral = 0
    sha_exe,           // o SHA-256 do exe não confere
    bytes_iniciais,    // os bytes do início da função não conferem
};
[[nodiscard]] const char* skip_name(Skip s) noexcept;

struct Entry {
    std::string nome;
    std::uint64_t va;                    // endereço absoluto esperado (ImageBase + RVA)
    std::vector<std::uint8_t> prologo;   // bytes iniciais esperados (guarda contra exe diferente)
    Mode modo = Mode::original;
    bool armado = false;                 // resultado da decisão: patch aplicado?
    Skip motivo = Skip::modo_original;
    std::atomic<std::uint64_t> chamadas{0};
    std::atomic<std::uint64_t> diferencas{0};     // só no modo comparar
    std::atomic<std::uint64_t> nao_comparadas{0};  // comparar: pulou (nulo/sobreposição/>4 KiB)

    Entry(std::string n, std::uint64_t v, std::vector<std::uint8_t> p)
        : nome(std::move(n)), va(v), prologo(std::move(p)) {}
};

// Decisão pura. Preenche modo/armado/motivo. Precedência: original < geral < sha < prólogo.
void decide(Entry& e, bool geral, bool sha_ok, bool prologo_ok) noexcept;

class Registry {
public:
    Entry& add(std::string nome, std::uint64_t va, std::vector<std::uint8_t> prologo);
    void apply_config(const Config& c);  // copia o modo do ini para cada entrada (ausente = original)

    // Decide todas. sha_ok é global; prologo_ok(e) é checado por entrada (no Windows,
    // lendo a memória do módulo; nos testes, um callback qualquer).
    template <class CheckProlog>
    void decide_all(bool geral, bool sha_ok, CheckProlog&& prologo_ok) {
        for (auto& up : entries_) decide(*up, geral, sha_ok, prologo_ok(*up));
    }

    [[nodiscard]] const std::vector<std::unique_ptr<Entry>>& entries() const noexcept { return entries_; }
    [[nodiscard]] Entry* find(const std::string& nome) noexcept;
    void dump(Report& r) const;  // escreve o resumo no relatório

private:
    std::vector<std::unique_ptr<Entry>> entries_;
};

}  // namespace d3priv
