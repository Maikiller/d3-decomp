// sub_140f90790 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T;
struct T4 { T4(const int&,const int&); char p[0x18]; };
T4* f(){ return new T4(1,2); }
