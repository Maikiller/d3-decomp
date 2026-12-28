// flags: /O2 /TP /GS-
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); }; struct S{char p[0x10]; O o; char q[0x140]; int z;};
extern "C" void sub_1405248a0(S* s){ s->o.v3(); s->z=0; }
