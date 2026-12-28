typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int x,y; } P;
P *sub_140b25490(char *c, P *o)
{
    int a = *(int*)(c+0x58), b = *(int*)(c+0x48);
    o->x = b >= a ? b : a;
    o->y = *(int*)(c+0x5c) + *(int*)(c+0x4c);
    return o;
}
