// funclet de unwind EH (operator delete de `new S_140f5bd30` quando o ctor lanca): [rbp+0x28], sizeof=0x218
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5bd30 (.text$x), nao o pai
struct S_140f5bd30 { char b[0x218]; S_140f5bd30(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5bd30(long long p0,long long p1,long long p2,long long p3) { int x; u3(&x); g0(); u2(new S_140f5bd30); u(p0); u(p1); u(p2); u(p3); u3(&x); }
