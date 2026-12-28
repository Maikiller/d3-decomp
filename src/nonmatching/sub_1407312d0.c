typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern char *sub_14017dce0(void *);
extern int *sub_140189840(void *, void *);
extern void *sub_1401757a0(int, int, int, int);
extern int sub_1408cf0d0(const char *, void *, int, void *);
extern int sub_14017dcd0(void *, const char *);
extern const char g_140fc6ead[];
int f(void *a, void *e, void *r, void **out, void *s)
{
    int *x = sub_140189840(e, out);
    void *buf;
    x[0] = 0;
    if (sub_14017dcd0(s, g_140fc6ead)) {
fail:
        x[1] = 0;
        *out = 0;
        return 0;
    }
    buf = sub_1401757a0(0x400, 4, 0, 1);
    *out = buf;
    x[1] = sub_1408cf0d0(sub_14017dce0(s), buf, 0x400, r);
    if (!x[1]) goto fail;
    return sub_14017dcd0(s, g_140fc6ead) == 0;
}
