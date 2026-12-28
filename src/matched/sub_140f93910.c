// sub_140f93910 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x4a0]; };
void h9(int,int,int,int,int,int,int,int,int);
T* f(int a){ h9(0,1,2,3,4,5,6,7,8); return new T(); }
