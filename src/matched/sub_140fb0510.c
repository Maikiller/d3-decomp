// funclet de unwind EH (operator delete de `new S_140fb0510` quando o ctor lanca): [rbp+0x100], sizeof=0x58
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140fb0510 (.text$x), nao o pai
struct S_140fb0510 { char b[0x58]; S_140fb0510(); };
void g29(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb0510() { g29(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb0510); }
