// funclet de unwind EH (operator delete de `new S_140f96640` quando o ctor lanca): [rbp+0xc0], sizeof=0xb8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f96640 (.text$x), nao o pai
struct S_140f96640 { char b[0xb8]; S_140f96640(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f96640() { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f96640); }
