// Phase 3b — offline replay/validation of a D3HDLR trace (per-opcode capture).
// Reads include/d3priv/trace_hdlr.hpp (contract shared with the capture).
//
// STATUS: engine v2 (§Effect). Parses the complete format:
//   header (versao, efeito_k) + per record: PRE snapshot of the msg,
//   n_eventos×Evento (subcall: alvo_va,args[4],ret) and n_snaps×(SnapCab+pre+post).
// Validates GENERICALLY, without hardcoding a target:
//   - SNAPS: seeds a "shadow memory" with the PRE of all regions of the record,
//     runs the registered reimpl of the opcode (which writes by absolute VA), and compares
//     the resulting shadow byte for byte against the captured POST of each region.
//   - EVENTS: runs the registered reimpl of alvo_va with args[4] and compares ret.
// The reimpls enter the registry as each handler is decoded
// (REG_SNAP/REG_EVENTO below); it starts empty → opcodes without reimpl count as
// "pending" (coverage), never as silently validated.
// Compat: versao 1 (or efeito_k=0, without events/snaps) → only the stable summary.
//
// Usage: handler_replay <arq.bin>
//   exit 0 = parse ok; 2 = invalid/truncated trace or wrong usage.
//
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude tools/handler_replay.cpp -o /tmp/handler_replay
// Self-test (synthetic, without a real trace): g++ -std=c++20 -O2 -DHDLR_SELFTEST -Iinclude ...
#include "d3priv/trace_hdlr.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <optional>
#include <vector>

namespace tr = d3priv::trace;

namespace {

constexpr std::uint32_t kMaxMsgTam = 0x400;   // cap of the msg snapshot (see header)
constexpr std::uint32_t kMaxSnapLen = 0x10000; // defensive cap per region (64 KiB)
constexpr std::uint32_t kMaxItens = 4096;      // defensive cap of events/snaps per record

// ---- parse ----------------------------------------------------------------

struct SnapParsed {
    tr::SnapCab cab;
    std::vector<std::uint8_t> pre, pos;
};

struct RegParsed {
    tr::HdlrReg hdr;
    std::vector<std::uint8_t> msg;        // PRE snapshot of the msg (msg_tam bytes)
    std::vector<tr::Evento> eventos;
    std::vector<SnapParsed> snaps;
};

bool pega(const std::vector<std::uint8_t>& d, std::size_t& pos, void* dst, std::size_t n) {
    if (pos + n > d.size()) return false;
    std::memcpy(dst, d.data() + pos, n);
    pos += n;
    return true;
}

// ---- shadow memory (generic: resolves any VA that falls in a region) ----
//
// The reimpl writes by absolute VA; the shadow keeps a MUTABLE copy of the PRE of
// each region of the record. ptr(va,len) returns a pointer into the shadow (or nullptr
// if the write falls outside every captured region — then the replay does not cover it and marks it).
class Shadow {
public:
    explicit Shadow(std::vector<SnapParsed>& snaps) : snaps_(snaps) {
        buf_.resize(snaps.size());
        for (std::size_t i = 0; i < snaps.size(); ++i) buf_[i] = snaps[i].pre;  // seeds with PRE
    }
    // Mutable pointer to [va, va+len) if it fits entirely in a region; otherwise nullptr.
    std::uint8_t* ptr(std::uint64_t va, std::uint32_t len) {
        for (std::size_t i = 0; i < snaps_.size(); ++i) {
            std::uint64_t b = snaps_[i].cab.base_ptr;
            std::uint64_t e = b + snaps_[i].cab.len;
            if (va >= b && va + len <= e) {
                fora_ = false;
                return buf_[i].data() + (va - b);
            }
        }
        fora_ = true;
        return nullptr;
    }
    // Compares the resulting shadow against the captured POST of each region.
    // true = all regions match. fills *difs with the number of diverging regions.
    bool confere(int* difs) const {
        int d = 0;
        for (std::size_t i = 0; i < snaps_.size(); ++i)
            if (buf_[i] != snaps_[i].pos) ++d;
        if (difs) *difs = d;
        return d == 0;
    }
    bool houve_fora() const { return fora_; }

private:
    std::vector<SnapParsed>& snaps_;
    std::vector<std::vector<std::uint8_t>> buf_;
    bool fora_ = false;
};

// Context handed to each reimpl.
struct Ctx {
    const tr::HdlrReg& reg;
    const std::uint8_t* msg;
    std::uint32_t msg_tam;
    std::uint64_t msg_ptr;
    const std::vector<tr::Evento>& eventos;
    const std::vector<SnapParsed>& snaps;
};

// SNAP reimpl: applies the handler effect on the shadow (writes by absolute VA).
using ReimplSnap = std::function<void(Shadow&, const Ctx&)>;
// EVENT reimpl (trampoline): given args[4], returns the expected ret.
using ReimplEvento = std::function<std::uint64_t(const std::uint64_t (&)[4])>;

// ---- reimpl registries (filled as each handler is decoded) -
// Empty for now: every opcode/target falls into "pending" (coverage), never silently
// validated. REG_SNAP(opcode, lambda) / REG_EVENTO(alvo_va, lambda) add them.
std::map<std::uint32_t, ReimplSnap>& regSnaps() {
    static std::map<std::uint32_t, ReimplSnap> m;
    return m;
}
std::map<std::uint64_t, ReimplEvento>& regEventos() {
    static std::map<std::uint64_t, ReimplEvento> m;
    return m;
}

// REAL reimpls derived from the disasm of F2 (r12=msg) + handler (see docs).
// Thin 1-region setters: value = u32 at msg+off_val; write to singleton+off_dst.
// The singleton region is the only Snap that changes; we write to the 1st region that
// holds off_dst+4. Hypothesis grounded in the disasm — the validation itself confirms
// (dif = incorrect). Confirm on the 1st v2 capture with these opcodes.
namespace {
// Copies n bytes from msg+off_val to singleton+off_dst (in the 1st region that holds them).
void copia_campo(Shadow& sh, const Ctx& c, std::uint32_t off_val, std::uint32_t off_dst,
                 std::uint32_t n) {
    if (c.msg_tam < off_val + n) return;
    for (const auto& s : c.snaps)
        if (auto* p = sh.ptr(s.cab.base_ptr + off_dst, n)) { std::memcpy(p, c.msg + off_val, n); break; }
}
struct ReimplsReais {
    ReimplsReais() {
        // op 159 EndOfTick:  mov ecx,[r12+0xc]; call 0x1401ca030 -> [singleton+0x120]=ecx
        regSnaps()[159] = [](Shadow& sh, const Ctx& c) { copia_campo(sh, c, 0xc, 0x120, 4); };
        // op 211 WorldStatus: edx=[r12+0xc]; ecx=[r12+0x8]; call 0x140261860 -> [singleton+0x40]=edx
        regSnaps()[211] = [](Shadow& sh, const Ctx& c) { copia_campo(sh, c, 0xc, 0x40, 4); };
        // op 210 KillCount: ecx=[r12+0x8]->get_singleton; [sing+0x60..0x6c]=msg[0xc..0x18] (3×u32)
        regSnaps()[210] = [](Shadow& sh, const Ctx& c) { copia_campo(sh, c, 0xc, 0x60, 12); };
        // op 256 TimedEvent: NOT a setter — allocates a heap node and inserts into a linked list
        //   (copies msg[0x8..0x18] into the node, increments counter, updates head/tail). The node address
        //   varies per run → not replayable byte for byte by a fixed region. DEFER (later phase).
    }
} g_reais;
}  // namespace

#ifdef HDLR_SELFTEST
// Test reimpl: opcode 0x1234 writes the u32 0xCAFEBABE at base_ptr+0x120 of the
// 1st region; target 0xAABB adds args[0]+args[1]. Exercises both compare paths.
struct SelfTestReg {
    SelfTestReg() {
        regSnaps()[0x1234] = [](Shadow& sh, const Ctx& c) {
            std::uint64_t base = c.snaps.empty() ? 0 : c.snaps[0].cab.base_ptr;
            std::uint32_t v = 0xCAFEBABE;
            if (auto* p = sh.ptr(base + 0x120, 4)) std::memcpy(p, &v, 4);
        };
        regEventos()[0xAABB] = [](const std::uint64_t (&a)[4]) { return a[0] + a[1]; };
    }
} g_selftest;
#endif

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: handler_replay <arq.bin>\n");
        return 2;
    }
    std::ifstream f(argv[1], std::ios::binary);
    if (!f) {
        std::fprintf(stderr, "não abriu %s\n", argv[1]);
        return 2;
    }
    std::vector<std::uint8_t> d((std::istreambuf_iterator<char>(f)), {});

    std::size_t pos = 0;
    tr::HdlrCabecalho cab{};
    if (!pega(d, pos, &cab, sizeof cab)) {
        std::fprintf(stderr, "traço menor que o cabeçalho (%zu bytes)\n", d.size());
        return 2;
    }
    if (std::memcmp(cab.magic, "D3HDLR\0\0", 8) != 0) {
        std::fprintf(stderr, "magic inválido (não é D3HDLR)\n");
        return 2;
    }
    if (cab.versao != 1 && cab.versao != 2) {
        std::fprintf(stderr, "versão %u não suportada (espera 1 ou 2)\n", cab.versao);
        return 2;
    }

    // --- parse of all records ---
    std::vector<RegParsed> regs;
    for (;;) {
        if (pos == d.size()) break;  // clean end
        RegParsed r{};
        if (!pega(d, pos, &r.hdr, sizeof r.hdr)) {
            std::fprintf(stderr, "traço truncado no HdlrReg #%zu (offset %zu)\n", regs.size(), pos);
            return 2;
        }
        if (r.hdr.msg_tam > kMaxMsgTam) {
            std::fprintf(stderr, "msg_tam absurdo (%u) no reg #%zu — corrompido\n",
                         r.hdr.msg_tam, regs.size());
            return 2;
        }
        r.msg.resize(r.hdr.msg_tam);
        if (!pega(d, pos, r.msg.data(), r.hdr.msg_tam)) {
            std::fprintf(stderr, "snapshot de msg truncado no reg #%zu\n", regs.size());
            return 2;
        }
        if (r.hdr.n_eventos > kMaxItens || r.hdr.n_snaps > kMaxItens) {
            std::fprintf(stderr, "n_eventos/n_snaps absurdo no reg #%zu — corrompido\n", regs.size());
            return 2;
        }
        r.eventos.resize(r.hdr.n_eventos);
        for (std::uint32_t i = 0; i < r.hdr.n_eventos; ++i)
            if (!pega(d, pos, &r.eventos[i], sizeof(tr::Evento))) {
                std::fprintf(stderr, "evento truncado no reg #%zu\n", regs.size());
                return 2;
            }
        r.snaps.resize(r.hdr.n_snaps);
        for (std::uint32_t i = 0; i < r.hdr.n_snaps; ++i) {
            SnapParsed& s = r.snaps[i];
            if (!pega(d, pos, &s.cab, sizeof(tr::SnapCab))) {
                std::fprintf(stderr, "SnapCab truncado no reg #%zu\n", regs.size());
                return 2;
            }
            if (s.cab.len > kMaxSnapLen) {
                std::fprintf(stderr, "snap len absurdo (%u) no reg #%zu — corrompido\n",
                             s.cab.len, regs.size());
                return 2;
            }
            s.pre.resize(s.cab.len);
            s.pos.resize(s.cab.len);
            if (!pega(d, pos, s.pre.data(), s.cab.len) || !pega(d, pos, s.pos.data(), s.cab.len)) {
                std::fprintf(stderr, "corpo do snap truncado no reg #%zu\n", regs.size());
                return 2;
            }
        }
        regs.push_back(std::move(r));
    }

    // --- stable summary (always) ---
    std::map<std::uint32_t, long> por_opcode;
    std::uint32_t msg_tam_min = ~0u, msg_tam_max = 0;
    long com_efeito = 0;
    for (const auto& r : regs) {
        por_opcode[r.hdr.opcode]++;
        msg_tam_min = std::min(msg_tam_min, r.hdr.msg_tam);
        msg_tam_max = std::max(msg_tam_max, r.hdr.msg_tam);
        if (r.hdr.n_eventos || r.hdr.n_snaps) com_efeito++;
    }
    std::printf("D3HDLR v%u | base=0x%llx | efeito_k=%u\n", cab.versao,
                (unsigned long long)cab.base_imagem, cab.efeito_k);
    std::printf("registros: %zu | opcodes distintos: %zu | msg_tam [%u..%u]\n", regs.size(),
                por_opcode.size(), regs.empty() ? 0 : msg_tam_min, msg_tam_max);
    std::printf("opcode : contagem\n");
    for (const auto& [op, n] : por_opcode) std::printf("  %5u : %ld\n", op, n);

    if (com_efeito == 0) {
        std::printf("\n(sem §Efeito: traço estável v1 — nada a validar)\n");
        return 0;
    }

    // --- §Effect validation (generic) ---
    // Per opcode: samples with effect, validated (all regions match), difs, pending.
    // sn_msgobj/sn_ext: changed region is the msg object itself (base==msg_ptr)
    // or an external object (base!=msg_ptr) — distinct semantic categories (REC2).
    struct Tot {
        long amostras = 0, validados = 0, difs = 0, pendente_snap = 0, fora = 0;
        long sn_msgobj = 0, sn_ext = 0;
    };
    std::map<std::uint32_t, Tot> porop;
    long ev_tot = 0, ev_ok = 0, ev_dif = 0, ev_pend = 0;

    for (auto& r : regs) {
        // Events (trampolines): args[4] → ret.
        for (const auto& ev : r.eventos) {
            ev_tot++;
            auto it = regEventos().find(ev.alvo_va);
            if (it == regEventos().end()) { ev_pend++; continue; }
            std::uint64_t ret = it->second(ev.args);
            (ret == ev.ret) ? ev_ok++ : ev_dif++;
        }
        // Snaps (effect in memory): reimpl over the shadow (PRE) vs POST.
        if (r.hdr.n_snaps == 0) continue;
        Tot& t = porop[r.hdr.opcode];
        t.amostras++;
        for (const auto& s : r.snaps)
            (s.cab.base_ptr == r.hdr.msg_ptr ? t.sn_msgobj : t.sn_ext)++;
        auto it = regSnaps().find(r.hdr.opcode);
        if (it == regSnaps().end()) { t.pendente_snap++; continue; }
        Shadow sh(r.snaps);
        Ctx ctx{r.hdr, r.msg.data(), r.hdr.msg_tam, r.hdr.msg_ptr, r.eventos, r.snaps};
        it->second(sh, ctx);
        if (sh.houve_fora()) t.fora++;
        int difs = 0;
        sh.confere(&difs) ? t.validados++ : (t.difs++, 0);
    }

    std::printf("\n=== §Efeito ===\n");
    std::printf("registros com efeito: %ld de %zu\n", com_efeito, regs.size());
    std::printf("\n-- SNAPS por opcode (amostras / validados / difs / pendente / fora-de-regiao"
                " | snaps: msg-obj / externo) --\n");
    long snap_val = 0, snap_dif = 0, snap_pend = 0, opcobertos = 0;
    for (const auto& [op, t] : porop) {
        std::printf("  op %5u : %ld / %ld / %ld / %ld / %ld | %ld / %ld\n", op, t.amostras,
                    t.validados, t.difs, t.pendente_snap, t.fora, t.sn_msgobj, t.sn_ext);
        snap_val += t.validados; snap_dif += t.difs; snap_pend += t.pendente_snap;
        if (t.validados || t.difs) opcobertos++;
    }
    std::printf("  TOTAL snaps: validados=%ld difs=%ld pendente(sem reimpl)=%ld | opcodes com reimpl=%ld/%zu\n",
                snap_val, snap_dif, snap_pend, opcobertos, porop.size());
    std::printf("\n-- EVENTOS (trampolins) --\n");
    std::printf("  total=%ld ok=%ld difs=%ld pendente(sem reimpl)=%ld | reimpls registrados=%zu\n",
                ev_tot, ev_ok, ev_dif, ev_pend, regEventos().size());

    if (snap_dif || ev_dif)
        std::printf("\nATENÇÃO: há DIVERGÊNCIAS (snap difs=%ld, evento difs=%ld) — reimpl incorreto "
                    "ou efeito não modelado.\n", snap_dif, ev_dif);
    return 0;  // parse/run ok; difs are reported, not a process error.
}
