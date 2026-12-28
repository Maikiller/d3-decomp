// funclet de unwind EH (operator delete de `new S_140f4d690` quando o ctor lanca): [rbp+0x30], sizeof=0x268
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f4d690 (.text$x), nao o pai
struct S_140f4d690 { char b[0x268]; S_140f4d690(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4d690() { new S_140f4d690; }
