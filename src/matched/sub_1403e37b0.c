/* 0x1403e37b0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; u64 key; } N; typedef struct { u64 n; N **b; } M;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
#pragma code_seg()
#pragma code_seg(".aux")
static __forceinline N *find(M *m, u64 key) { N *n; for (n = m->b[mix(key) & (m->n - 1)]; n; n = n->next) if (key == n->key) return n; __assume(0); }
#pragma code_seg()
char *sub_1403e37b0(M *m, u64 *k) { return (char*)find(m, *k) + 16; }
