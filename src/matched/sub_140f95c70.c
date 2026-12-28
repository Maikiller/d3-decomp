// funclet de unwind EH (operator delete de `new S_140f95c70` quando o ctor lanca): [rbp+0x88], sizeof=0xe0
// flags: /O2 /TP /GS- /EHsc ; a funcao casada e o dtor$0 gerado dentro de sub_140f95c70 (.text$x), nao o pai
struct S_140f95c70 { char b[0xe0]; S_140f95c70(); };
void g13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f95c70(long long p0) { g13(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f95c70); u(p0); }
