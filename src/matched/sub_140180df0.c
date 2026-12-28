typedef struct O O;
typedef struct { void *p[2]; void *(*f)(O *, void *, void *, void *, const char *, int); } V;
struct O { V *v; };
extern const char g[];
void s(O *o, void *a, void *b, void *c) { o->v->f(o, a, b, c, g, 0); }
