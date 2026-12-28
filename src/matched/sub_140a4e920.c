#include <string.h>
struct S{long long p0;char* str;long long len;char p1[0x18];int n;int pad;long long q;long long r;}; void f(S* s){ memset(&s->q,0,16); memset(&s->n,0,4); s->str[0]=0; s->len=0; }