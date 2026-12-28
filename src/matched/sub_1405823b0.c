// flags: /O2 /TP /GS-
struct S{ char p[0x58]; int k; }; extern "C" void g(int,int,void*,void*,void*,void*);
extern "C" void sub_1405823b0(S* s,void* a,void* b,void* c){ g(3,s->k,s,a,b,c); }
