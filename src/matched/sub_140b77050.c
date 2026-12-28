typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*FN)(void *, void *, void *, void *, u8, u64, u32);
typedef struct { u64 a; FN volatile f; void *ctx; } C;
void sub_140b77050(C *c, void *a, void *b)
{
    c->f(c->ctx, 0, a, b, 1, 0, 0);
}
