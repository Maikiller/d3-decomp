typedef struct O O;
typedef struct VT { void *s[5]; void (*f)(O*); } VT;
typedef struct N { void *a; void *b; } N;
struct O { VT *vt; void *x; N *n; void *y; void *cur; };
void f(O *o){ o->cur=o->n->b; o->vt->f(o); }
