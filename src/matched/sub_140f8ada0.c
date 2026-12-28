// sub_140f8ada0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x48]; };
void h11(int,int,int,int,int,int,int,int,int,int,int);
T* f(int a){ h11(0,1,2,3,4,5,6,7,8,9,10); return new T(); }
