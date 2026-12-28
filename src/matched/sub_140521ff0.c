// flags: /O2 /TP /GS-
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(void*); };
struct C{ char p[0x48]; O* o; }; struct B{ char p[0x20]; C* c; }; extern "C" B* g();
extern "C" void sub_140521ff0(void* x){ g()->c->o->v5(x); }
