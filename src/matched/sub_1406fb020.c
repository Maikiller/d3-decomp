extern void* g(void*);
extern void h(void*,void*);
void f(void*a,void*b,void*c,void*d){ h(d,g(c)); }
