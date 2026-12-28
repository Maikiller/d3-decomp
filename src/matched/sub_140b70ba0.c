typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a; u32 b; } S;
S *sub_140b70ba0(S *s, u64 a, u32 *b)
{
    s->b = *b; s->a = a;
    return s;
}
