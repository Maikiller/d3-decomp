typedef struct O O;
typedef struct VT { void *a[6]; int (*f30)(O*,void*); void *b[5]; int (*f60)(O*,void*); } VT;
struct O { VT *vt; };
void *g(void*); O *h(void*); int k(O*,void*);
int f(void *p){ O *o=h(g(p)); int r=o->vt->f30(o,p); if(!r){ r=o->vt->f60(o,p); if(!r) r=k(o,p); } return r; }
