extern char g_vt[];
typedef struct { void *vt; char b; int c; } S;
S *f(S *s){ s->b=1; s->vt=g_vt; s->c=0; return s; }
