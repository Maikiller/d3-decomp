// flags: /O2 /TP /GS-
extern "C" void* g(void*); extern "C" void* h(void*); extern "C" void j(void*,void*);
static __forceinline void w(void* q,void* o){ j(o,q); }
extern "C" void sub_1403e2010(void* p){ w(p,h(g(p))); }
