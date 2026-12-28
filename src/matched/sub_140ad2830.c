typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct N { struct N *p, *l, *r; u64 key; char val; } N;
void *sub_140ad2830(N *h, u64 *k, void *def){ N *w = h, *n = h->p; while (n) { if (!(n->key < *k)) { w = n; n = n->l; } else n = n->r; } if (w != h && !(*k < w->key)) return &w->val; return def; }
