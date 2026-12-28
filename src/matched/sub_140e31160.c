extern char g_vt[];
typedef struct { void *vt; int a; void *p; } S;
S *f(S *s, S *o){ s->vt=g_vt; s->a=o->a; s->p=o->p; return s; }
