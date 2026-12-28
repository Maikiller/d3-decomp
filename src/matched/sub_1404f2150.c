typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1404f2150(u8 *o, int v)
{
    u8 *p = *(u8 **)(o + 0x18);
    if (p) {
        *(u32 *)(p + 0x10) |= 8;
        *(int *)(p + 0x24) = v;
    }
}
