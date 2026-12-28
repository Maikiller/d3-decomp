extern void* g(void*);
__declspec(dllimport) int h(void*);
void f(void*a,void*b,char*o,void*d){ *o=(char)h(g(d)); }
