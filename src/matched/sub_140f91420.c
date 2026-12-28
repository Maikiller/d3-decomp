// funclet de unwind EH (operator delete de `new S_140f91420` quando o ctor lanca): [rbp+0xa8], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f91420 (.text$x), nao o pai
struct S_140f91420 { char b[0x30]; S_140f91420(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f91420(long long p0) { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f91420); u(p0); }
