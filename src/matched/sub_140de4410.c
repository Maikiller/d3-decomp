#pragma code_seg(".aux")
struct A0{char d[0x50]; __forceinline A0(){d[0]=0;} ~A0();};
struct A:A0{__forceinline A(){} ~A();};
struct C{char d; __forceinline C(){d=0;} ~C();};
#pragma code_seg()
struct S{A a; C b; S(int);};
S::S(int){}
