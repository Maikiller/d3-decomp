// funclet de unwind EH (operator delete de `new S_140f9db00` quando o ctor lanca): [rbp+0x90], sizeof=0x10
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f9db00 (.text$x), nao o pai
struct S_140f9db00 { char b[0x10]; S_140f9db00(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f9db00() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f9db00); }
