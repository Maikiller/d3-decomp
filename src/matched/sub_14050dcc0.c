typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
float sub_14050dcc0(u8 *p)
{
    if (*(int *)(p + 0xa68))
        return *(float *)(p + 0xa70);
    return *(float *)(p + 0x14ac);
}
