// funclet de unwind EH (operator delete de `new S_140f48dc0` quando o ctor lanca): [rbp+0x30], sizeof=0x23008
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f48dc0 (.text$x), nao o pai
struct S_140f48dc0 { char b[0x23008]; S_140f48dc0(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f48dc0() { new S_140f48dc0; }
