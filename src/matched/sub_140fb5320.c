// funclet de unwind EH (operator delete de `new S_140fb5320` quando o ctor lanca): [rbp+0xa0], sizeof=0x88
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140fb5320 (.text$x), nao o pai
struct S_140fb5320 { char b[0x88]; S_140fb5320(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb5320() { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb5320); }
