// flags: /O2 /TP /GS-
struct O{ void** vt; }; struct C{ char p[0x10]; O* o; }; struct B{ char p[0x20]; C* c; }; extern "C" B* g();
extern "C" void sub_140522040(void* x){ O* o=g()->c->o; ((void(*)(O*,void*))o->vt[0x50/8])(o,x); }
