void*g(void); typedef struct{void*a,*b;}S; S*f(S*s){s->b=0; s->a=g(); return s;}
