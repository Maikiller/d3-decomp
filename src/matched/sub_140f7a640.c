// funclet de unwind EH (operator delete de `new S_140f7a640` quando o ctor lanca): [rbp+0x38], sizeof=0xf8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f7a640 (.text$x), nao o pai
struct S_140f7a640 { char b[0xf8]; S_140f7a640(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f7a640(long long p0) { g0(); u2(new S_140f7a640); u(p0); }
