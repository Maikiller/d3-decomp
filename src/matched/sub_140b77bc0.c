typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 k, v; } K; typedef struct { u32 *head; K *keys; u32 *next; } H;
u32 sub_140b77bc0(H *h, u64 *k, u32 b)
{
    u32 i;
    if (!h->head) return 0xffffffff;
    for (i = h->head[b]; i != 0xffffffff; i = h->next[i])
        if (h->keys[i].k == *k) break;
    return i;
}
