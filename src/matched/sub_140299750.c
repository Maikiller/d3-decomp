// flags: /O2 /TP /GS-
struct X{char p[0xa70]; unsigned v;}; extern "C" char gd; extern "C" X* g(void*); extern "C" void h(int);
extern "C" void sub_140299750(){ h(g(&gd)->v<=2); }
