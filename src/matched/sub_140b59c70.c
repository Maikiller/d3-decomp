typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*FN)(void *, void *, u8, void *);
void sub_140b59c70(char **c, void *a, void *b, u8 *d)
{
    char *r = *c;
    FN f = *(FN*)(r+0x1e0);
    if (f) f(a, b, *d, r+0x1f0);
}
