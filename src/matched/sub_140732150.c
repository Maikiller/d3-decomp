typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern int sub_140189ca0(void *, float *, s64);
extern int sub_140170f40(int, int, int);
extern void sub_140170df0(int, int, int, const char *);
extern const char g_140fd1b10[];
int f(void *a, float *out, char *d, void *s)
{
    float v;
    int r = sub_140189ca0(s, &v, F(short, d, 0x4c));
    if (r) return r;
    if ((d[0x30] & 0x10) && !(v >= F(float, d, 0x20) && !(v > F(float, d, 0x28)))) {
        if (sub_140170f40(2, 3, 0)) sub_140170df0(2, 3, 0, g_140fd1b10);
        return 2;
    }
    *out = v;
    return 0;
}
