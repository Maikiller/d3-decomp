/* 0x14037f9e0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; u64 key; char p[0x200]; int v; } N;
typedef struct { char p0[0x158]; u32 mask; char p1[0x168-0x15c]; N **b; } M;
static __forceinline N *find(M *m, u64 k) { N *n; for (n = m->b[((u32)k ^ (k >> 32)) & m->mask]; n; n = n->next) if (n->key == k) return n; return 0; }
int sub_14037f9e0(M *m, u64 *k) { N *n = find(m, *k); return n ? n->v : -1; }
