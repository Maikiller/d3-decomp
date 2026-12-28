// flags: /O2 /TP /GS-
struct S{char p[0x1e4]; int a; int b;}; extern "C" int g(S*);
extern "C" void sub_14037edf0(S* s){ s->b=g(s); s->a=1; }
