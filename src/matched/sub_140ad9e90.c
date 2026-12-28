typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct S { void **data; int i, n; } S;
void *sub_140ad9e90(S *s){ if (s->i < s->n) return s->data[s->i++]; return 0; }
