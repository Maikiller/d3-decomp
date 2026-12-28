// sub_140f88470 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T;
struct T4 { T4(const int&,const int&); char p[0x360]; };
void f(T** o,int a){ new T4(1,2); }
