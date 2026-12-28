// funclet de unwind EH (operator delete de `new S_140f44710` quando o ctor lanca): [rbp+0x58], sizeof=0x68
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f44710 (.text$x), nao o pai
struct S_140f44710 { char b[0x68]; S_140f44710(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f44710(long long p0) { g7(0,0,0,0,0,0,0); u2(new S_140f44710); u(p0); }
