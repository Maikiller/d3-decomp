// funclet de unwind EH (operator delete de `new S_140f59570` quando o ctor lanca): [rbp+0x48], sizeof=0xb00
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f59570 (.text$x), nao o pai
struct S_140f59570 { char b[0xb00]; S_140f59570(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f59570(long long p0) { g5(0,0,0,0,0); u2(new S_140f59570); u(p0); }
