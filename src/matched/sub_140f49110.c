// funclet de unwind EH (operator delete de `new S_140f49110` quando o ctor lanca): [rbp+0x40], sizeof=0xc8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f49110 (.text$x), nao o pai
struct S_140f49110 { char b[0xc8]; S_140f49110(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f49110() { g5(0,0,0,0,0); u2(new S_140f49110); }
