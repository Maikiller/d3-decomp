typedef unsigned __int64 u64;
typedef struct O O;
typedef struct VT { void (*f)(O*,int); } VT;
struct O { VT *vt; };
typedef struct { void *vt; O *p; void *q; } S;
extern char g_vt[];
void fr(void*,u64);
S *f(S *s, unsigned int flags){ s->vt=g_vt; if(s->p){ s->p->vt->f(s->p,1); } s->q=0; if(flags&1) fr(s,0x28); return s; }
