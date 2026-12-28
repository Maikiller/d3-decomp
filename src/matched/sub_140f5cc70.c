// funclet de unwind EH (operator delete de `new S_140f5cc70` quando o ctor lanca): [rbp+0x30], sizeof=0x1c
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5cc70 (.text$x), nao o pai
struct S_140f5cc70 { char b[0x1c]; S_140f5cc70(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5cc70() { new S_140f5cc70; }
