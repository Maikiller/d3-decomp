typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct N { u64 pc; struct N *left; struct N *right; char pad[0x28]; u64 val; } N;
#pragma code_seg(push, ".hlp")
static __forceinline N *par(N *n){ return (N *)(n->pc & ~1ull); }
#pragma code_seg(pop)

#pragma code_seg(push, ".hlp")
static __forceinline N *mn(N *n){ while (n->left) n = n->left; return n; }
#pragma code_seg(pop)

#pragma code_seg(push, ".hlp")
static __forceinline N *nx(N *n){ N *p; if (n->right) return mn(n->right); if (n == (p = par(n))->right) { do { n = p; } while (n == (p = par(n))->right); } if (n->right != p) n = p; return n; }
#pragma code_seg(pop)

u64 sub_140a95a80(N *h){ u64 sum = 0; N *n; for (n = h->left; n != h; n = nx(n)) sum += n->val; return sum; }
