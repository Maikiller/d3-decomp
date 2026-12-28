// flags: /O2 /TP /GS-
struct X{ int a; int b; }; extern "C" X* gx; extern "C" void g(int); extern "C" int* gy;
extern "C" void sub_1403dee90(){ g(gx->b); *gy=0; }
