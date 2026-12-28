typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern void sub_1406fe060(void *);
extern char *sub_1406fb760(void *, int, int, int, int);
extern char *sub_1406fba60(void *, int, int, int, int);
extern void *sub_1406fe130(void *, void *);
extern void sub_1406ff840(void *);
void *f(char *o, int a, int b)
{
    if (o[0x28] & 2) {
        void *r;
        sub_1406fe060(o);
        r = sub_1406fe130(o, F(void *, sub_1406fb760(o, a, 1, b, 0), 0x10));
        sub_1406ff840(o);
        return r;
    }
    return sub_1406fe130(o, F(void *, sub_1406fba60(o, a, 1, b, 0), 0x10));
}
