typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern char *sub_14017dce0(void *);
extern int *sub_140189840(void *, void *);
extern void *sub_1401757a0(int, int, int, int);
extern int sub_1408cf0d0(const char *, void *, int, void *);
int f(void *a, char *e, void *s, void **out)
{
    void *d = F(void *, e, 0x20);
    u64 t = (u64)-1;
    int *x;
    *out = sub_1401757a0(0x400, 4, 0, 1);
    x = sub_140189840(d, out);
    x[0] = 0;
    x[1] = sub_1408cf0d0(sub_14017dce0(s), *out, 0x400, &t);
    return 1;
}
