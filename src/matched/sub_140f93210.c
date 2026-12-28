// funclet de unwind EH (operator delete de `new S_140f93210` quando o ctor lanca): [rbp+0xc0], sizeof=0xd0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f93210 (.text$x), nao o pai
struct S_140f93210 { char b[0xd0]; S_140f93210(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f93210() { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f93210); }
