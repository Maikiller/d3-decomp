// flags: /O2 /TP /GS-
struct S{ char p[0x78]; void* v; }; extern "C" void g(S*);
extern "C" void sub_140d71ff0(S* s,void* v){ g(s); s->v=v; }
