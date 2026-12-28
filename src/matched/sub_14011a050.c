typedef struct{void*a;int b;int p;void*c,*d;int e;char g;}S;
S*f(S*s){s->b=1;s->a=0;s->c=0;s->d=0;s->g=0;s->e=1000000;return s;}
