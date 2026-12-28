// flags: /O2 /TP /GS-
struct X{ char p[0x20]; }; extern "C" void g(void*,X*); extern "C" void h(void*,X*);
extern "C" void sub_140774c50(void* a,void* b){ X x; g(a,&x); h(b,&x); }
