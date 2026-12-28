typedef struct{int a,b,c,d;}T;
void f(void*x,T*d,T*s){ d->d=s->d; d->a=s->a; d->b=s->b; d->c=s->c; }
