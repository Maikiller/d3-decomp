typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
#include <string.h>
#pragma intrinsic(memset)
extern char *sub_140189840(void *, void *);
extern int sub_14072f7c0(void *, u32);
extern void sub_140182180(void *, void *, int);
void f(void *a, void **h, char *d, void *r)
{
    char *x = sub_140189840(d, h);
    void *p = *h;
    memset(x, 0, 8);
    if (p) {
        F(int, x, 4) = sub_14072f7c0(p, F(u32, d, 0x30));
        if (F(u32, d, 0x30) & 0x40000) sub_140182180(x, r, 4);
    }
}
