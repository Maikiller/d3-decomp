void*g1(void*); void g2(void*,int); void g3(void*,void*);
typedef struct S{void*a;void(*fn)(void*);}S;
char f(S*s){void*r=g1(s); if(!r) return 1; s->fn(r); g2(s,0); g3(s,r);}
