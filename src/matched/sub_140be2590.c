typedef struct{float f[4];}V; typedef struct{void*a; void(*f)(void*,void*,V);char p[8];void*c;}S;
void sub_140be2590(S*s,void*x,V*v){ s->f(s->c,x,*v); }
