// funclet de unwind EH (operator delete de `new S_140f4c910` quando o ctor lanca): [rbp+0x68], sizeof=0x18
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f4c910 (.text$x), nao o pai
struct S_140f4c910 { char b[0x18]; S_140f4c910(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4c910(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f4c910); u(p0); }
