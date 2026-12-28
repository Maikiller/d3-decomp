typedef __int64 s64;
typedef struct O O;
typedef struct VT { void *s[5]; void *(*f)(O*, s64*); } VT;
struct O { VT *vt; };
void g(void*,void*,s64);
char f(O *o, void *d){ s64 n=0; void *p=o->vt->f(o,&n); g(d,p,(int)n); return 1; }
