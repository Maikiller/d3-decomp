// flags: /O2 /TP /GS-
struct O; typedef int (*Fn)(O*,int,int,int); struct O{ char p[0x68]; Fn f; }; struct S{ char p[0x2e8]; int v; };
extern "C" void sub_140d83d60(S* s,O* o){ s->v=o->f(o,0,0,0); }
