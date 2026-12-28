extern int g(void*);
void f(void*a,int*o,void*c,void*d){ *o=g(d)&1; }
