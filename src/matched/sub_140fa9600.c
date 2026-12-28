// sub_140fa9600 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T;
struct T4 { T4(const int&,const int&); char p[0x2e0]; };
T4* f(int a){ return new T4(1,2); }
