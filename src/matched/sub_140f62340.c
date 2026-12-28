// funclet de unwind EH (operator delete de `new S_140f62340` quando o ctor lanca): [rbp+0x40], sizeof=0x6690
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f62340 (.text$x), nao o pai
struct S_140f62340 { char b[0x6690]; S_140f62340(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f62340() { g5(0,0,0,0,0); u2(new S_140f62340); }
