// funclet de unwind EH (operator delete de `new S_140f58200` quando o ctor lanca): [rbp+0x38], sizeof=0xb0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f58200 (.text$x), nao o pai
struct S_140f58200 { char b[0xb0]; S_140f58200(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f58200(long long p0) { g0(); u2(new S_140f58200); u(p0); }
