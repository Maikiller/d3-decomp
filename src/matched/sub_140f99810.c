// funclet de unwind EH (operator delete de `new S_140f99810` quando o ctor lanca): [rbp+0xc0], sizeof=0xa8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f99810 (.text$x), nao o pai
struct S_140f99810 { char b[0xa8]; S_140f99810(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f99810() { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f99810); }
