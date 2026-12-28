// F4 — mass offline verification of the exe's scalar PURE/LEAF functions.
//
// Each "front" (float, medium int, small int, ...) lives in ITS OWN source
// src/portable/f4_<frente>.cpp: that is where the portable C++ reimplementations are,
// plus ONE function registrar_f4_<frente>() that records each function in the global registry.
// The runner tools/f4_runner.cpp sweeps the registry and, by signature, calls the
// ORIGINAL (mmap, ms_abi) against the reimpl with the SAME input bits,
// comparing the result bit by bit over 3 seeds. Nothing here calls the original
// or uses asm: reimpl 100% portable; difs=0 is the proof.
//
// Signatures are scalar (no pointer deref) -> safe with random
// input (TIER A). New arities come in as a new F4Sig + a case in the
// runner; the batch work (adding a function) stays inside the front's source.
#ifndef D3PRIV_F4_HPP
#define D3PRIV_F4_HPP

#include <cstdint>
#include <vector>

namespace d3priv {

// Supported signatures. Name: R_<ret>_<args>. f=float, i=int.
enum F4Sig {
    SIG_I_F = 0,   // int   (float)
    SIG_F_FF,      // float (float,float)
    SIG_F_5F,      // float (float,float,float,float,float)        (4 reg + 1 stack)
    SIG_F_9F,      // float (f,f,f,f,f,f,f,f,f)                     (4 reg + 5 stack)
    SIG_I_II,      // int   (int,int)
    SIG_I_K7I,     // int   (int k in [0,6], int)   (k indexes a local table)
};

struct F4Entry {
    std::uint64_t va;      // VA of the original in the exe (ImageBase 0x140000000)
    const char* nome;      // short label
    int sig;               // F4Sig
    void* reimpl;          // ptr to the portable reimplementation
};

std::vector<F4Entry>& f4_registro();
void f4_add(std::uint64_t va, const char* nome, int sig, void* reimpl);

// Per-front registrars (one per source). The runner calls the ones that exist.
void registrar_f4_float();
void registrar_f4_int_med();       // neo  
// void registrar_f4_int_small();  // worker 

}  // namespace d3priv

#endif
