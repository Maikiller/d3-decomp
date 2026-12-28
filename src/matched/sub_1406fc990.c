typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern int sub_1406fca30(void *);
extern int sub_1406fda10(int, int);
int f(char *o, int a, int b)
{
    if (sub_1406fca30(o) && !(o[0x28] & 0x20)) return 0;
    if (b && F(u32, F(char *, o, 0x20), 0x10c) >= F(u32, F(char *, o, 0x20), 0x100)) return 1;
    if (F(u32, o, 0x28) & 0x400) {
        if (a && sub_1406fda10(0, a)) return 1;
    } else {
        u32 x = F(u32, o, 0x80);
        if (x) return F(u32, o, 0x84) + a > x;
    }
    return 0;
}
