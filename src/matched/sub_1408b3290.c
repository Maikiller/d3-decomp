extern void*V[]; void d(void*,unsigned long long);
#pragma code_seg(".aux")
struct Z{__forceinline ~Z(){}};
struct C{~C();};
struct B:Z{void*vt; __forceinline ~B(){vt=V;}};
struct W:B{__forceinline ~W(){}};
#pragma code_seg()
void*f(W*p,unsigned fl){p->~W(); if(fl&1) d(p,0x18); return p;}
