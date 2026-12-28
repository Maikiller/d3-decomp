extern char g1;
void* G(void*);
void H(void*, void*, void*, int);
#pragma code_seg(".x")
__forceinline void* W(){ return G(&g1); }
#pragma code_seg()
void f(void*a, void*b, void*c, void*d){ int z=0; H(W(), c, d, z); }
