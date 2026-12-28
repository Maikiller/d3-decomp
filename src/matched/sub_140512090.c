typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_140512090(u8 *p)
{
    *(int *)(p + 0xa60) = -1;
    *(u64 *)(p + 0xa64) = 0;
    *(u64 *)(p + 0xa6c) = 0;
    *(u64 *)(p + 0xa84) = 0;
    *(int *)(p + 0xa8c) = 0;
    *(int *)(p + 0xa44) = 1;
}
