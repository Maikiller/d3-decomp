// funclet de unwind EH (operator delete de `new S_140f65e40` quando o ctor lanca): [rbp+0x20], sizeof=0x210
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f65e40 (.text$x), nao o pai
struct S_140f65e40 { char b[0x210]; S_140f65e40(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f65e40(long long p0,long long p1,long long p2,long long p3) { g0(); u2(new S_140f65e40); u(p0); u(p1); u(p2); u(p3); }
