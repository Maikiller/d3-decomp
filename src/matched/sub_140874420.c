#include <string.h>
struct S{char p[0x10];int a;int b;int c;}; void f(S* s){ s->b=0; s->c=-1; memset(&s->a,0,4); }