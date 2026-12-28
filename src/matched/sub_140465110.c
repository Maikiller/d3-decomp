// flags: /O2 /TP /GS-
extern "C" char a; extern "C" char b; extern "C" void g(void*,int);
extern "C" void sub_140465110(){ g(&a,0); g(&b,0); }
