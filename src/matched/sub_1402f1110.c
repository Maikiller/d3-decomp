// flags: /O2 /TP /GS-
struct X{void* a;}; extern "C" X* g(); extern "C" char gd; extern "C" void h(void*,void*); extern "C" void j(int);
extern "C" void sub_1402f1110(){ h(g()->a,&gd); j(1); }
