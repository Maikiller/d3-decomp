typedef unsigned long long u64; u64*g(void*,int,int); extern void*D;
typedef struct{u64 a;int b,c;u64 d;void*e;}S;
S*f(S*s,int n){char t[8]; u64 v; s->b=n; s->c=(n+7)>>3; v=*g(t,n+7>>3,1); s->a=v; s->d=v; s->e=D; return s;}
