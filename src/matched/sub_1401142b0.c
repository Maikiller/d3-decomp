extern char D[]; typedef struct{void*a,*b,*c;char d;void*e;}S;
S*f(S*s,void*b,void*a){s->a=a; s->e=D; s->b=b; s->c=a; s->d=0; return s;}
