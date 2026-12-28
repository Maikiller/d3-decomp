// flags: /O2 /TP /GS-
struct S{ char p[0x78]; void* a; void* b; }; extern "C" void* g();
extern "C" void sub_140a4eab0(S* s){ s->a=g(); s->b=g(); }
