typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct K { int lo; int hi; };
struct Rd;
extern "C" void sub_140719c20(Rd *, int);
extern "C" void sub_140719c90(Rd *);
extern "C" char sub_14071b0b0(Rd *, K *, const void *);
extern "C" int sub_14071a690(Rd *);
extern "C" void *sub_1401757a0(int, int, int, int);
extern "C" char sub_14071b520(Rd *, void *, int, int);
extern "C" void sub_1401756f0(void *, int);
extern "C" const char g_14107bd88[];
#pragma code_seg(push, ".hlp")
struct Rd { u64 a, b; Rd(int m) { sub_140719c20(this, m); } ~Rd() { sub_140719c90(this); } };
#pragma code_seg(pop)
int f(void *u, u32 *src, void **out, int *len)
{
    {
        Rd rd(1);
        *out = 0;
        *len = 0;
        u32 v = *src;
        K k = { (signed char)v, (int)(v >> 8) };
        if (sub_14071b0b0(&rd, &k, g_14107bd88)) {
            int n = sub_14071a690(&rd);
            *len = n;
            *out = sub_1401757a0(n, 4, 0, 0);
            if (!sub_14071b520(&rd, *out, *len, 0)) {
                sub_1401756f0(*out, 0);
                *out = 0;
            }
        }
    }
    if (*out && *len) return 1;
    *len = 0;
    *out = 0;
    return 0;
}
