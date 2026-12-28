// funclet de unwind EH (operator delete de `new S_140f5e120` quando o ctor lanca): [rbp+0x30], sizeof=0x7f0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5e120 (.text$x), nao o pai
struct S_140f5e120 { char b[0x7f0]; S_140f5e120(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5e120() { new S_140f5e120; }
