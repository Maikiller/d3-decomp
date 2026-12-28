typedef struct{unsigned short a;unsigned char b,c;int d,e,f;void*g;}S;
void f(S*s,S*d){d->a=s->a;d->b=s->b;d->c=s->c;d->d=s->d;d->e=s->e;d->f=s->f;d->g=s->g;}
