// flags: /O2 /TP /GS-
struct S{ char p[0xa0]; int a,b; }; extern "C" void g(int,int); extern "C" void h(int);
extern "C" void sub_1403a1c10(S* s){ g(s->a,0); h(s->b); }
