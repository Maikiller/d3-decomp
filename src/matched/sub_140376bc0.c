// flags: /O2 /TP /GS-
struct P{ int a,b; }; struct S; struct VT{ void* x; void* y; void (*f)(void*,P*); }; struct O{VT* v;}; struct S{ char p[0x50]; O* o; };
extern "C" void sub_140376bc0(S* s,int a,int b){ if(s->o){ VT* v=s->o->v; P p; p.a=a; p.b=b; v->f(s->o,&p); } }
