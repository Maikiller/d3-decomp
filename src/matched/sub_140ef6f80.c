// flags: /O2 /TP /GS-
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); }; struct S{ char p[0x20]; O* o; int k; };
extern "C" bool sub_140ef6f80(S* s){ if(s->k==10) return s->o->v4()!=0; return true; }
