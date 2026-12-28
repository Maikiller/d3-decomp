// funclet de unwind EH (operator delete de `new S_140f5d950` quando o ctor lanca): [rbp+0x30], sizeof=0x980
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5d950 (.text$x), nao o pai
struct S_140f5d950 { char b[0x980]; S_140f5d950(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5d950() { new S_140f5d950; }
