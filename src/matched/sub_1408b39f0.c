extern void *D[], *E[], *K[], *M[];
#define V(p,o) (*(void* volatile*)((char*)(p)+(o)))
void G(void*,unsigned __int64);
void *f(void**p,unsigned fl){p[0]=D; if(fl&1)G(p,24); return p;}
