typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_140503f30(u8 *p)
{
    u64 n = *(u64 *)(p + 0x38);
    u32 i;
    for (i = 0; i < n; i++)
        if ((*(int **)(p + 0x30))[i])
            return 1;
    return 0;
}
