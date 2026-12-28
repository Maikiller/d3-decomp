typedef unsigned long long u;
typedef struct { u a,b,c; void * volatile d; u e; void * volatile f_, * volatile g; volatile int h; int i; } S;
void f(S *s,void *d,void *g,void *ff,int h){ s->a=0;s->b=0;s->c=0;s->e=0;s->i=0;s->h=h;s->g=g;s->f_=ff;s->d=d; }
