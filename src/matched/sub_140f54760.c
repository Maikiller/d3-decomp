// funclet de unwind EH (operator delete de `new S_140f54760` quando o ctor lanca): [rbp+0x30], sizeof=0x17a0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f54760 (.text$x), nao o pai
struct S_140f54760 { char b[0x17a0]; S_140f54760(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f54760() { new S_140f54760; }
