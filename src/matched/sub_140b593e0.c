typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*FN)(u32, void *, void *);
void sub_140b593e0(char **c, u32 *a, void *b)
{
    char *r = *c;
    FN f = *(FN*)(r+0x180);
    if (f) f(*a, b, r+0x190);
}
