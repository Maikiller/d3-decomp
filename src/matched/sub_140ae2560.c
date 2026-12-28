typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct N { struct N *p, *l, *r; u64 k1; int k2; int pad; void *val; } N;
typedef struct K { u64 k1; int k2; } K;
#pragma code_seg(push, ".hlp")
static __forceinline int less(const K *a, const K *b){ if (a->k1 < b->k1) return 1; if (a->k1 > b->k1) return 0; return a->k2 < b->k2; }
#pragma code_seg(pop)

#pragma code_seg(push, ".hlp")
static __forceinline N *lb(N *h, K *k){ N *w = h, *n = h->p; while (n) { if (less((K*)&n->k1, k)) n = n->r; else { w = n; n = n->l; } } return w; }
#pragma code_seg(pop)

void *sub_140ae2560(N *h, K *k){ N *w = lb(h, k); if (w != h && !less(k, (K*)&w->k1)) return w->val; return 0; }
