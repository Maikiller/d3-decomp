extern void*V[]; void d(void*,unsigned long long); void d2(void*);
#pragma code_seg(".aux")
struct B{char x[0x28]; ~B();};
struct S:B{__forceinline ~S(){*(void**)x=V; d2(*(void**)(x+0x20)); *(void**)(x+0x20)=0;}};
#pragma code_seg()
void*f(S*s,unsigned fl){s->~S(); if(fl&1) d(s,0x28); return s;}
