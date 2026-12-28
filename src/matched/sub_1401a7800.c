typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char d[24]; } E;
typedef struct { char pad[0x120]; E **pages; char pad2[0x40]; u32 bits; } S;
E *sub_1401a7800(S *s, u16 i)
{
    return &s->pages[(u64)i >> (u8)s->bits][i & ((1u << s->bits) - 1)];
}
