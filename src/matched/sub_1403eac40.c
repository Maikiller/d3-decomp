// flags: /O2 /TP /GS-
struct X{ char p[0x18]; unsigned char f; }; extern "C" char gd; extern "C" X* g(void*); extern "C" void h(int);
extern "C" void sub_1403eac40(){ X* x=g(&gd); h((~(x->f>>2))&1); }
