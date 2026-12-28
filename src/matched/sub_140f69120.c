// funclet de unwind EH (operator delete de `new S_140f69120` quando o ctor lanca): [rbp+0x38], sizeof=0x1e00
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f69120 (.text$x), nao o pai
struct S_140f69120 { char b[0x1e00]; S_140f69120(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f69120(long long p0) { g0(); u2(new S_140f69120); u(p0); }
