// funclet de unwind EH (operator delete de `new S_140f92520` quando o ctor lanca): [rbp+0x90], sizeof=0x228
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f92520 (.text$x), nao o pai
struct S_140f92520 { char b[0x228]; S_140f92520(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f92520() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f92520); }
