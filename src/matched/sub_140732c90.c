extern void* g(int);
extern void h(void*,void*);
void f(void*a,void*b,int*c,void*d){ h(d,g(*c)); }
