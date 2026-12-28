extern void* g(void*);
__declspec(dllimport) int h(void*);
void f(void*a,void*b,int*o,void*d){ *o=(int)h(g(d)); }
