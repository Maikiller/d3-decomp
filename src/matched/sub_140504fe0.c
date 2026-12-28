typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_140504fe0(u8 *p, int i)
{
    if (i >= 0 && i < *(int *)(p + 0x20))
        return (*(int **)(p + 0x18))[i];
    return 0;
}
