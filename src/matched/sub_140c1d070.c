// flags: /O2 /TP /GS-
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void*); }; struct S{ O* o; int a; int n; char p[0x7c]; int c; }; struct B{ char p[0x28]; void* q; };
extern "C" void sub_140c1d070(S* s,B* b){ s->o->v7(b->q); s->c-=s->n; }
