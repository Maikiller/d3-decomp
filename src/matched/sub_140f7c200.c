// funclet de unwind EH (operator delete de `new S_140f7c200` quando o ctor lanca): [rbp+0x30], sizeof=0x40
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f7c200 (.text$x), nao o pai
struct S_140f7c200 { char b[0x40]; S_140f7c200(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f7c200() { new S_140f7c200; }
