typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_140510110(u8 *d, u8 *s)
{
    *(int *)(d + 0xa84) = 0;
    *(int *)(d + 0xa60) = *(int *)(s + 0x9f8);
    *(int *)(d + 0xa64) = *(int *)(s + 0x9fc);
    *(int *)(d + 0xa68) = *(int *)(s + 0xa00);
    *(int *)(d + 0xa6c) = *(int *)(s + 0xa04);
    *(int *)(d + 0xa70) = *(int *)(s + 0xa08);
    *(int *)(d + 0xa74) = *(int *)(s + 0xa0c);
    *(int *)(d + 0xa78) = *(int *)(s + 0xa10);
    *(int *)(d + 0xa7c) = *(int *)(d + 0x504);
    *(int *)(d + 0xa80) = *(int *)(d + 0x508);
}
