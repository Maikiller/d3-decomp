typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern int *sub_140189840(void *, void *);
extern void *sub_140733a40(void *, int *, int, const char *, int, void *);
extern void sub_1408cdfd0(void *, int);
extern const char g_141099610[];
void f(void *a, void **out, void *al, void **src)
{
    int *x = sub_140189840(src, out);
    if (!x[1])
        *out = 0;
    else {
        *out = sub_140733a40(al, x, 8, g_141099610, 0x3a1, *src);
        sub_1408cdfd0(*out, x[1]);
    }
}
