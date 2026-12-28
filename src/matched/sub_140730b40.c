typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern void *sub_14017e180(void *);
extern char *sub_14017dce0(void *);
extern int sub_1406deb80(int, const char *);
int f(void *o, char *d, void *s, int *out)
{
    if (sub_14017e180(s)) {
        int k = ((int (*)(void *, void *, int *))VF(o, 0x140))(o, F(void *, d, 0x20), out);
        int r = sub_1406deb80(k, sub_14017dce0(s));
        if ((r == -1 || r == -2) && k != -1 && sub_14017e180(s)) {
            *out = -2;
            return 0;
        }
        *out = r;
    } else
        *out = -1;
    return 1;
}
