typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a, b; } P;
P *sub_1409181d0(P *first, P *last, P *dst)
{
    for (; first != last; ++first, ++dst) { dst->a = first->a; dst->b = first->b; first->b = 0; }
    return dst;
}
