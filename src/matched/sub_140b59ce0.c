typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*FN)(void *, u32, void *, void *);
void sub_140b59ce0(char **c, void *a, u32 *b, void *d)
{
    char *r = *c;
    FN f = *(FN*)(r+0x1c0);
    if (f) f(a, *b, d, r+0x1d0);
}
