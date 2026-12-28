typedef unsigned __int64 u64;
u64 g(void*);
void h(void*,u64,u64);
void f(void *p){ h(p,0,g(p)); }
