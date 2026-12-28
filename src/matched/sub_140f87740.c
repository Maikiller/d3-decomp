// sub_140f87740 (29 bytes) flags: /O2 /GS- /EHsc /TP; alvo = funclet dtor$0 de f
struct T;
struct T4 { T4(const int&,const int&); char p[0xd8]; };
void f(T** o,int a){ new T4(1,2); }
