typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_140505970(u8 *p, int i, int v)
{
    if (i >= 0 && i < *(int *)(p + 0x38))
        (*(int **)(p + 0x30))[i] = v;
}
