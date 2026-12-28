// funclet de unwind EH (operator delete de `new S_140f61640` quando o ctor lanca): [rbp+0x30], sizeof=0xa60
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f61640 (.text$x), nao o pai
struct S_140f61640 { char b[0xa60]; S_140f61640(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f61640() { new S_140f61640; }
