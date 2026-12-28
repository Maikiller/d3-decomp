// sub_140f8cbd0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T;
struct T4 { T4(const int&,const int&); char p[0x8d8]; };
T4* f(){ return new T4(1,2); }
