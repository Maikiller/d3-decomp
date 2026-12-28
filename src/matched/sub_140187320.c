extern void* g(void*);
__declspec(dllimport) int h(void*);
void f(void*a,void*b,short*o,void*d){ *o=(short)h(g(d)); }
