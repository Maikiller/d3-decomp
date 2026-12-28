extern void* g(void*);
extern int h(void*);
void f(void*a,void*b,int*o,void*d){ *o=(int)h(g(d)); }
