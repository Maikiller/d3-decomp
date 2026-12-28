// flags: /O2 /TP /GS-
struct S{ char p[0x3580]; int v; }; extern "C" void g(S*); extern "C" __declspec(noreturn) void h(S*,int);
extern "C" void sub_140ea8b90(S* s,int v){ s->v=v; g(s); h(s,v); }
