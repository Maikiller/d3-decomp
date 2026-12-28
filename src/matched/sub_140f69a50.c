// funclet de unwind EH (operator delete de `new S_140f69a50` quando o ctor lanca): [rbp+0x50], sizeof=0x50
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f69a50 (.text$x), nao o pai
struct S_140f69a50 { char b[0x50]; S_140f69a50(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f69a50() { g7(0,0,0,0,0,0,0); u2(new S_140f69a50); }
