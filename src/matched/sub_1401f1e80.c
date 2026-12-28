typedef unsigned u32;
struct K { u32 pad; u32 a; u32 b; u32 c; };
struct S { char p[0x28]; struct K** v; int n; };
#pragma code_seg(".aux")
static __forceinline int less(struct K* e, struct K* k){ return k->a>e->a || (k->a==e->a && (k->b>e->b || (k->c>0 && e->c==0))); }
#pragma code_seg()
int f(struct S* s, struct K* k){ int i=0; while(i<s->n && less(s->v[i],k)) i++; return i; }
