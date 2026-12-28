// funclet de unwind EH (operator delete de `new S_140f8a750` quando o ctor lanca): [rbp+0x90], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f8a750 (.text$x), nao o pai
struct S_140f8a750 { char b[0x30]; S_140f8a750(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a750() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a750); }
