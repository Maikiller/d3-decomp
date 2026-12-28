// funclet de unwind EH (operator delete de `new S_140f5e080` quando o ctor lanca): [rbp+0x30], sizeof=0xe28
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f5e080 (.text$x), nao o pai
struct S_140f5e080 { char b[0xe28]; S_140f5e080(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5e080() { new S_140f5e080; }
