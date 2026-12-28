// flags: /O2 /TP /GS-
struct S{ char p[0x10]; void* v; }; extern "C" void g(S*,int);
extern "C" S* sub_140e314f0(S* s){ s->v=0; g(s,-1); return s; }
