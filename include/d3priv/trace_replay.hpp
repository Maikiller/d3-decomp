#pragma once

// Offline side of Phase 3b: context of ONE trace record, handed to each
// replay_runner adapter. Only depends on the format in trace.hpp.

#include "d3priv/trace.hpp"

#include <cstdint>
#include <vector>

namespace d3priv::trace {

// A blob loaded from the file.
struct Regiao {
    Blob cab;
    std::vector<unsigned char> dados;
};

// Blobs of a Reg + ARENA with a MUTABLE copy of each INPUT blob.
//
// blob_por_arg returns the bytes as recorded (they never change). The stateful
// function runs over the arena (local_de_va) and the adapter then compares the arena
// with the OUTPUT blobs. `blobs` has to outlive the Contexto, and the
// returned pointers are valid while the Contexto exists.
//
// Limitation: each blob has its own copy. If two input blobs
// overlap in VA, writing to one copy does not show in the other.
class Contexto {
public:
    explicit Contexto(const std::vector<Regiao>& blobs) : blobs_(blobs) {
        for (const Regiao& b : blobs_) {
            if (b.cab.quando != kEntrada) continue;
            Copia c{b.cab.va, b.cab.tam, b.dados};
            if (c.dados.empty()) c.dados.resize(1);  // an empty blob still has an address
            arena_.push_back(std::move(c));
        }
    }

    Contexto(const Contexto&) = delete;
    Contexto& operator=(const Contexto&) = delete;

    // First blob with (de_arg, quando); nullptr if none. A present blob with
    // 0 bytes returns a non-null pointer. tam_out is optional (0 if absent).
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

    // Translates a game VA to the arena: start of an input blob or any
    // byte INSIDE it; otherwise nullptr. With more than one candidate, the one that
    // starts exactly at va wins and, then, the largest.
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
