// funclet de unwind EH (operator delete de `new S_140f96690` quando o ctor lanca): [rbp+0xc8], sizeof=0x118
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f96690 (.text$x), nao o pai
struct S_140f96690 { char b[0x118]; S_140f96690(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f96690(long long p0) { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f96690); u(p0); }
