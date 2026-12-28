// sub_140faf1f0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T;
struct T4 { T4(const int&,const int&); char p[0x150]; };
T4* f(int a,int b,int c){ return new T4(1,2); }
