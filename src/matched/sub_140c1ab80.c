typedef unsigned long long u;
typedef struct { u x; unsigned short *b; unsigned short *e; u n; } S;
u f(S *s){ u len=s->e - s->b; if(len >= s->n){ s->e = s->b + (s->n-1); len=s->n-1; } *s->e=0; return len; }
