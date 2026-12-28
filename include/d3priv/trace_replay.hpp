#pragma once

// Lado offline da Fase 3b: contexto de UM registro do traço, entregue a cada
// adaptador do replay_runner. Só depende do formato em trace.hpp.

#include "d3priv/trace.hpp"

#include <cstdint>
#include <vector>

namespace d3priv::trace {

// Um blob carregado do arquivo.
struct Regiao {
    Blob cab;
    std::vector<unsigned char> dados;
};

// Blobs de um Reg + ARENA com cópia MUTÁVEL de cada blob de ENTRADA.
//
// blob_por_arg devolve os bytes como foram gravados (nunca mudam). A função com
// estado roda sobre a arena (local_de_va) e o adaptador compara a arena depois
// com os blobs de SAÍDA. `blobs` tem de viver mais que o Contexto, e os
// ponteiros devolvidos valem enquanto o Contexto existir.
//
// Limite: cada blob tem a sua própria cópia. Se dois blobs de entrada se
// sobrepõem em VA, escrever numa cópia não aparece na outra.
class Contexto {
public:
    explicit Contexto(const std::vector<Regiao>& blobs) : blobs_(blobs) {
        for (const Regiao& b : blobs_) {
            if (b.cab.quando != kEntrada) continue;
            Copia c{b.cab.va, b.cab.tam, b.dados};
            if (c.dados.empty()) c.dados.resize(1);  // blob vazio ainda tem endereço
            arena_.push_back(std::move(c));
        }
    }

    Contexto(const Contexto&) = delete;
    Contexto& operator=(const Contexto&) = delete;

    // Primeiro blob com (de_arg, quando); nullptr se não houver. Blob presente com
    // 0 bytes devolve ponteiro não-nulo. tam_out é opcional (0 se ausente).
    const std::uint8_t* blob_por_arg(int de_arg, std::uint8_t quando,
                                     std::uint32_t* tam_out) const {
        static const std::uint8_t kVazio = 0;
        for (const Regiao& b : blobs_) {
            if (b.cab.quando != quando || b.cab.de_arg != de_arg) continue;
            if (tam_out) *tam_out = b.cab.tam;
            return b.dados.empty() ? &kVazio : b.dados.data();
        }
        if (tam_out) *tam_out = 0;
        return nullptr;
    }

    // Traduz um VA do jogo para a arena: início de um blob de entrada ou qualquer
    // byte DENTRO dele; senão nullptr. Com mais de um candidato, vence o que
    // começa exatamente em va e, depois, o maior.
    void* local_de_va(std::uint64_t va) {
        Copia* melhor = nullptr;
        for (Copia& c : arena_) {
            const bool inicio = va == c.va;
            if (!inicio && !(va > c.va && va - c.va < c.tam)) continue;
            const bool melhor_inicio = melhor && va == melhor->va;
            if (!melhor || (inicio && !melhor_inicio) ||
                (inicio == melhor_inicio && c.tam > melhor->tam))
                melhor = &c;
        }
        return melhor ? melhor->dados.data() + (va - melhor->va) : nullptr;
    }

private:
    struct Copia {
        std::uint64_t va;
        std::uint32_t tam;
        std::vector<unsigned char> dados;
    };

    const std::vector<Regiao>& blobs_;
    std::vector<Copia> arena_;
};

}  // namespace d3priv::trace
