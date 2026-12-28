typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { __int64 base; u8 pad[0x14]; int count; u8 pad2[8]; __int64 *arr; } O;
void sub_140da1db0(O *o, __int64 old)
{
    __int64 *p = o->arr;
    __int64 d = o->base - old;
    __int64 *e = p + o->count;
    for (; p < e; p++)
        if (*p)
            *p += d;
}
