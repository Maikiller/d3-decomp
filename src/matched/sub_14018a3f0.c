// flags: /O2 /TP /GS-
struct S{ char p[0x18]; void* v; }; extern "C" void g(S*);
extern "C" void sub_14018a3f0(S* s){ void* v=s->v; g(s); s->v=v; }
