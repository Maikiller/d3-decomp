typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a, b; } R;
R *sub_140b200c0(char *c, R *o)
{
    char *p = *(char**)(c+8);
    o->a = *(u64*)(p+0x28);
    o->b = *(u64*)(p+0x38);
    return o;
}
