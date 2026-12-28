// flags: /O2 /TP /GS-
extern "C" void* g(void*); extern "C" void h(void*,void*);
static __forceinline void w(void* q,void* o){ h(o,q); }
extern "C" void sub_1403c47a0(char* p,void* q){ w(q,g(p+0xa68)); }
