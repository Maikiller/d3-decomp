typedef struct S{void* a; int b;} S;
typedef struct O O;
typedef struct V{void* f[9]; void (*m)(O*,int);} V;
struct O{V* v;};
extern S* g1;
extern char D[];
extern O* F(void*);
void f(void){ S* s=g1; O* o; s->a=0; s->b=0; o=F(D); o->v->m(o,0); }
