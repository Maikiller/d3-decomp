// flags: /O2 /TP /GS-
struct S{ char p[0x10]; int n; }; extern "C" void g(S*,int);
extern "C" void sub_140195980(S* s){ while(s->n) g(s,0); }
