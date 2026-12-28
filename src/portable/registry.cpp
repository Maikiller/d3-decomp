// Registro de funções (implementação). Contrato: include/d3priv/registry.hpp.

#include "d3priv/registry.hpp"

#include "d3priv/report.hpp"

namespace d3priv {

const char* skip_name(Skip s) noexcept {
    switch (s) {
        case Skip::nenhum: return "trocada";
        case Skip::modo_original: return "modo original";
        case Skip::geral_desligado: return "interruptor geral desligado";
        case Skip::sha_exe: return "SHA do exe nao confere";
        case Skip::bytes_iniciais: return "bytes iniciais diferentes";
    }
    return "?";
}

void decide(Entry& e, bool geral, bool sha_ok, bool prologo_ok) noexcept {
    e.armado = false;
    if (e.modo == Mode::original) {
        e.motivo = Skip::modo_original;
        return;
    }
    if (!geral) {
        e.motivo = Skip::geral_desligado;
        return;
    }
    if (!sha_ok) {
        e.motivo = Skip::sha_exe;
        return;
    }
    if (!prologo_ok) {
        e.motivo = Skip::bytes_iniciais;
        return;
    }
    e.armado = true;
    e.motivo = Skip::nenhum;
}

Entry& Registry::add(std::string nome, std::uint64_t va, std::vector<std::uint8_t> prologo) {
    entries_.push_back(std::make_unique<Entry>(std::move(nome), va, std::move(prologo)));
    return *entries_.back();
}

void Registry::apply_config(const Config& c) {
    for (auto& up : entries_) up->modo = c.modo_de(up->nome);
}

Entry* Registry::find(const std::string& nome) noexcept {
    for (auto& up : entries_)
        if (up->nome == nome) return up.get();
    return nullptr;
}

void Registry::dump(Report& r) const {
    std::size_t trocadas = 0;
    for (const auto& up : entries_)
        if (up->armado) ++trocadas;
    r.line("registro: %zu funcoes, %zu trocadas", entries_.size(), trocadas);
    for (const auto& up : entries_) {
        const Entry& e = *up;
        r.line("  %-16s 0x%llx modo=%s %s chamadas=%llu diferencas=%llu nao_comparadas=%llu",
               e.nome.c_str(),
               static_cast<unsigned long long>(e.va), mode_name(e.modo),
               e.armado ? "[ativa]" : skip_name(e.motivo),
               static_cast<unsigned long long>(e.chamadas.load()),
               static_cast<unsigned long long>(e.diferencas.load()),
               static_cast<unsigned long long>(e.nao_comparadas.load()));
    }
}

}  // namespace d3priv
