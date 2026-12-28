// funclet de unwind EH (operator delete de `new S_140f54390` quando o ctor lanca): [rbp+0x60], sizeof=0xb90
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f54390 (.text$x), nao o pai
struct S_140f54390 { char b[0xb90]; S_140f54390(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f54390() { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f54390); }
