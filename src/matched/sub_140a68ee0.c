#include <string.h>
struct S{char p[0x370];volatile unsigned char a;char p1[3];unsigned char b;}; bool f(S* s){ unsigned char x=s->a; return !x && s->b != x; }