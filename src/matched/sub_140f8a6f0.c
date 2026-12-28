// funclet de unwind EH (operator delete de `new S_140f8a6f0` quando o ctor lanca): [rbp+0xa8], sizeof=0x38
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f8a6f0 (.text$x), nao o pai
struct S_140f8a6f0 { char b[0x38]; S_140f8a6f0(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a6f0(long long p0) { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a6f0); u(p0); }
