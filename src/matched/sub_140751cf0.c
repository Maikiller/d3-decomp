#include <string.h>
extern "C" { void sub_140721b00(void*); extern void *g_14175fc38; }
struct M{ char p[0x10]; int c; int a; __int64 b; void *s; };
extern "C" void sub_140751cf0(M*o){ sub_140721b00(o); memset(&o->a,0,4); o->b=0; o->s=g_14175fc38; memset(&o->c,0,4); }
