// funclet de unwind EH (operator delete de `new S_140f633d0` quando o ctor lanca): [rbp+0x50], sizeof=0x2f0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f633d0 (.text$x), nao o pai
struct S_140f633d0 { char b[0x2f0]; S_140f633d0(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f633d0() { g7(0,0,0,0,0,0,0); u2(new S_140f633d0); }
