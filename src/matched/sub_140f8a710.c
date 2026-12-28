// funclet de unwind EH (operator delete de `new S_140f8a710` quando o ctor lanca): [rbp+0xa0], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f8a710 (.text$x), nao o pai
struct S_140f8a710 { char b[0x30]; S_140f8a710(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a710() { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a710); }
