// funclet de unwind EH (operator delete de `new S_140f45880` quando o ctor lanca): [rbp+0x68], sizeof=0x48
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f45880 (.text$x), nao o pai
struct S_140f45880 { char b[0x48]; S_140f45880(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f45880(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f45880); u(p0); }
