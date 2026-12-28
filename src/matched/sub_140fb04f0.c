// funclet de unwind EH (operator delete de `new S_140fb04f0` quando o ctor lanca): [rbp+0xf8], sizeof=0x58
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140fb04f0 (.text$x), nao o pai
struct S_140fb04f0 { char b[0x58]; S_140fb04f0(); };
void g27(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb04f0(long long p0) { g27(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb04f0); u(p0); }
