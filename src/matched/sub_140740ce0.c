// flags: /O2 /TP /GS-
extern "C" void g(void*,int);
struct S{ long long a; char b; };
extern "C" void sub_140740ce0(S* s){ g(s,0xc); s->a=-1; s->b=0; }
