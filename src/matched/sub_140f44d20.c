// funclet de unwind EH (operator delete de `new S_140f44d20` quando o ctor lanca): [rbp+0x30], sizeof=0x10
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f44d20 (.text$x), nao o pai
struct S_140f44d20 { char b[0x10]; S_140f44d20(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f44d20() { new S_140f44d20; }
