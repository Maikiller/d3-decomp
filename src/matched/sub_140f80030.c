// funclet de unwind EH (operator delete de `new S_140f80030` quando o ctor lanca): [rbp+0x58], sizeof=0x28
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f80030 (.text$x), nao o pai
struct S_140f80030 { char b[0x28]; S_140f80030(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f80030(long long p0) { g7(0,0,0,0,0,0,0); u2(new S_140f80030); u(p0); }
