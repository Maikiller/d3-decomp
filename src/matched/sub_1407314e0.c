extern unsigned* g(void*);
extern void h(char*,unsigned);
void f(void*a,void*b,char*c,void*d){ unsigned*q=g(d); h(c+q[0],q[1]); }
