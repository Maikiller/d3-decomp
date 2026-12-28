// funclet de unwind EH (operator delete de `new S_140f5a630` quando o ctor lanca): [rbp+0x48], sizeof=0x320
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5a630 (.text$x), nao o pai
struct S_140f5a630 { char b[0x320]; S_140f5a630(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5a630(long long p0) { g5(0,0,0,0,0); u2(new S_140f5a630); u(p0); }
