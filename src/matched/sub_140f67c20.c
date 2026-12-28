// funclet de unwind EH (operator delete de `new S_140f67c20` quando o ctor lanca): [rbp+0x30], sizeof=0xc8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f67c20 (.text$x), nao o pai
struct S_140f67c20 { char b[0xc8]; S_140f67c20(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f67c20() { new S_140f67c20; }
