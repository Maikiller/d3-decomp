// funclet de unwind EH (operator delete de `new S_140f47230` quando o ctor lanca): [rbp+0x48], sizeof=0x28
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f47230 (.text$x), nao o pai
struct S_140f47230 { char b[0x28]; S_140f47230(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f47230(long long p0) { g5(0,0,0,0,0); u2(new S_140f47230); u(p0); }
