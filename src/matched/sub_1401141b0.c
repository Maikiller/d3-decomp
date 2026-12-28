typedef struct{void*a;int b,c;void*d;void*e;}S;
S*f(S*s,void*p,int n,void*q,void*r){s->b=n; s->c=(n+7)>>3; s->e=r; s->a=p; s->d=q; return s;}
