// flags: /O2 /TP /GS-
struct O{ virtual void v(); }; struct VT{ char p[0x2e8]; void (*f)(void*,int); }; struct Ob{ VT* vt; }; struct B{ char p[0x10]; Ob* o; }; struct A{ char p[0x20]; B* b; }; extern "C" A* g(); extern "C" void h();
extern "C" void sub_14036b1e0(){ Ob* o=g()->b->o; o->vt->f(o,0); h(); }
