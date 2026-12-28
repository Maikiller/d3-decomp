#include <emmintrin.h>
struct S { int a,b,c,d,e,f; };
struct T { double x[3]; };
struct O { char p[0x4a8]; struct S s; int f4c0; };
void sub_14065e290(struct O*, struct S*);
void sub_14065e200(struct O* o, int x){ struct S s = {0,0,-1,-1,1,-1}; if(o->f4c0) s=o->s; s.b=x; sub_14065e290(o,&s); }
