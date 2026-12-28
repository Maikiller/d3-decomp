// funclet de unwind EH (operator delete de `new S_140f69040` quando o ctor lanca): [rbp+0x30], sizeof=0x16c8
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f69040 (.text$x), nao o pai
struct S_140f69040 { char b[0x16c8]; S_140f69040(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f69040() { new S_140f69040; }
