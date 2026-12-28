typedef void (*F)(void*,void*,unsigned);
extern void g(void*,unsigned long long,void*,unsigned long long);
void f(void**o,void*a,unsigned b,void*p){ if(!p) ((F)(((void**)*o)[2]))(o,a,b); else g(a,b,p,0); }
