#include <string.h>
struct S{long long p0;char* str;long long len;char p1[0x18];int n;}; void f(S* s){ memset(&s->n,0,4); s->str[0]=0; s->len=0; }