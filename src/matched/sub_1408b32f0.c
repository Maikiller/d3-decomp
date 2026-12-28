// flags: /O2 /TP /GS-
struct D{ char p[0x80]; int v; }; struct S{ D* a; void* b; }; extern "C" void* g(int);
extern "C" S* sub_1408b32f0(S* s,D* d){ s->a=d; s->b=g(d->v); return s; }
