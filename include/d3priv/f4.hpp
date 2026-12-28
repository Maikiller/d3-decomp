// F4 — verificacao offline em massa de funcoes PURAS/LEAF escalares do exe.
//
// Cada "frente" (float, int-medio, int-pequeno, ...) mora no SEU fonte
// src/portable/f4_<frente>.cpp: la ficam as reimplementacoes portaveis em C++
// e UMA funcao registrar_f4_<frente>() que anota cada funcao no registro global.
// O runner tools/f4_runner.cpp varre o registro e, por assinatura, chama a
// ORIGINAL (mmap, ms_abi) contra a reimpl com os MESMOS bits de entrada,
// comparando o resultado bit a bit sobre 3 sementes. Nada aqui chama a original
// nem usa asm: reimpl 100% portavel; difs=0 e prova.
//
// Assinaturas sao escalares (sem deref de ponteiro) -> seguras com entrada
// aleatoria (TIER A). Novas aridades entram como um novo F4Sig + um case no
// runner; o trabalho de lote (adicionar funcao) fica dentro do fonte da frente.
#ifndef D3PRIV_F4_HPP
#define D3PRIV_F4_HPP

#include <cstdint>
#include <vector>

namespace d3priv {

// Assinaturas suportadas. Nome: R_<ret>_<args>. f=float, i=int.
enum F4Sig {
    SIG_I_F = 0,   // int   (float)
    SIG_F_FF,      // float (float,float)
    SIG_F_5F,      // float (float,float,float,float,float)        (4 reg + 1 pilha)
    SIG_F_9F,      // float (f,f,f,f,f,f,f,f,f)                     (4 reg + 5 pilha)
    SIG_I_II,      // int   (int,int)
    SIG_I_K7I,     // int   (int k em [0,6], int)   (k indexa tabela local)
};

struct F4Entry {
    std::uint64_t va;      // VA da original no exe (ImageBase 0x140000000)
    const char* nome;      // rotulo curto
    int sig;               // F4Sig
    void* reimpl;          // ponteiro p/ a reimplementacao portavel
};

std::vector<F4Entry>& f4_registro();
void f4_add(std::uint64_t va, const char* nome, int sig, void* reimpl);

// Registradores por frente (um por fonte). O runner chama os que existirem.
void registrar_f4_float();
void registrar_f4_int_med();       // neo  
// void registrar_f4_int_small();  // worker 

}  // namespace d3priv

#endif
