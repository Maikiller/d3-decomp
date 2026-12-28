extern void g(void*,void*,...);
extern void* gG;
void f(void*a,void*b,float*c,void*d){ g(d,gG,*c); }
