// funclet de unwind EH (operator delete de `new S_140f8a730` quando o ctor lanca): [rbp+0x98], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f8a730 (.text$x), nao o pai
struct S_140f8a730 { char b[0x30]; S_140f8a730(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a730(long long p0) { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a730); u(p0); }
