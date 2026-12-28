// funclet de unwind EH (operator delete de `new S_140fb4710` quando o ctor lanca): [rbp+0xe0], sizeof=0x60
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140fb4710 (.text$x), nao o pai
struct S_140fb4710 { char b[0x60]; S_140fb4710(); };
void g25(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb4710() { g25(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb4710); }
