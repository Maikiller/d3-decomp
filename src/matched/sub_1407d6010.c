typedef struct { char pad[0x50]; void *a; int n; } S;
void g(void*,void*,void*,int,void*);
void f(S *s, void *d){ g(d,(char*)s+0x68,s->a,s->n,(char*)s+0x16c); }
