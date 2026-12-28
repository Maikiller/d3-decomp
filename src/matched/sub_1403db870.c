// flags: /O2 /TP /GS-
struct X{ char p[0x1efc]; int v; }; extern "C" X* gx; extern "C" int g(); extern "C" void h(int);
extern "C" void sub_1403db870(){ gx->v=1; h(g()); }
