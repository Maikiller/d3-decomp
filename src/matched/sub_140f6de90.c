// funclet de unwind EH (operator delete de `new S_140f6de90` quando o ctor lanca): [rbp+0x78], sizeof=0x70
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f6de90 (.text$x), nao o pai
struct S_140f6de90 { char b[0x70]; S_140f6de90(); };
void g11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f6de90(long long p0) { g11(0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f6de90); u(p0); }
