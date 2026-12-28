#pragma once

// Relatório da Fase 0, em arquivo, seguro entre threads. Registra as funções
// nossas em uso, as contagens e, em queda, qual função nossa estava ativa na
// thread que caiu. Portável (só std); o gancho de exceção que chama on_crash()
// fica no lado Windows.

#include <cstdio>
#include <mutex>
#include <string>

namespace d3priv {

class Report {
public:
    // Abre em modo texto, truncando; grava um cabeçalho. false se não abrir.
    bool open(const std::string& path);
    void close();

    // Uma linha com carimbo de tempo, segura entre threads (estilo printf).
    void line(const char* fmt, ...)
#if defined(__GNUC__)
        __attribute__((format(printf, 2, 3)))
#endif
        ;

    // Marca/limpa a função nossa ativa NESTA thread (barata; sem bloqueio).
    void set_current(const char* nome) noexcept;
    void clear_current() noexcept;
    [[nodiscard]] const char* current() const noexcept;  // da thread que chama

    // Chamado pelo handler de exceção, na thread que caiu: grava a função ativa
    // e dá flush. Usa write/flush diretos, sem alocar.
    void on_crash(const char* contexto) noexcept;

private:
    std::mutex mu_;
    std::FILE* f_ = nullptr;
};

// Instância única usada pela DLL.
Report& report();

}  // namespace d3priv
