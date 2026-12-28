// funclet de unwind EH (operator delete de `new S_140f6cfb0` quando o ctor lanca): [rbp+0x70], sizeof=0x1168
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f6cfb0 (.text$x), nao o pai
struct S_140f6cfb0 { char b[0x1168]; S_140f6cfb0(); };
void g11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f6cfb0() { g11(0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f6cfb0); }
