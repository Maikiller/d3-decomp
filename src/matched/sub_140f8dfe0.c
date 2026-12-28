// sub_140f8dfe0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0xc0]; };
void h7(int,int,int,int,int,int,int);
void f(){ h7(0,1,2,3,4,5,6); new T(); }
