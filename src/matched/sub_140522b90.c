// flags: /O2 /TP /GS-
struct X{int a; int v;}; struct S{ char p[0x2b0]; int k; }; extern "C" X* g(int);
extern "C" int sub_140522b90(S* s){ X* x=g(s->k); if(x) return x->v; return -1; }
