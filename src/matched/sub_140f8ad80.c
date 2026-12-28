// funclet de unwind EH (operator delete de `new S_140f8ad80` quando o ctor lanca): [rbp+0x80], sizeof=0x48
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f8ad80 (.text$x), nao o pai
struct S_140f8ad80 { char b[0x48]; S_140f8ad80(); };
void g13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8ad80() { g13(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8ad80); }
