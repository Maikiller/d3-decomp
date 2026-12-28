typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_140512890(u8 *p)
{
    return *(int *)(p + 0xa78) && (p[0x18] & 4) && *(int *)(p + 0xa74);
}
