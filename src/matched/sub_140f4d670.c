// funclet de unwind EH (operator delete de `new S_140f4d670` quando o ctor lanca): [rbp+0x40], sizeof=0x220
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f4d670 (.text$x), nao o pai
struct S_140f4d670 { char b[0x220]; S_140f4d670(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4d670() { g5(0,0,0,0,0); u2(new S_140f4d670); }
