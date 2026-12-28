// funclet de unwind EH (operator delete de `new S_140f5cf40` quando o ctor lanca): [rbp+0x68], sizeof=0x1110
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5cf40 (.text$x), nao o pai
struct S_140f5cf40 { char b[0x1110]; S_140f5cf40(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5cf40(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f5cf40); u(p0); }
