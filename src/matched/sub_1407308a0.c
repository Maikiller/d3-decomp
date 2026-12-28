typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern void sub_140175490(void *, int);
void f(void *x, char *s)
{
    sub_140175490(s, 0x218);
    F(u64, s, 0x20c) = -1;
    F(u32, s, 0xc) = 0;
    F(u64, s, 0x70) = 0;
    F(u32, s, 0x78) = 0;
    F(u64, s, 0x80) = 0;
    F(u32, s, 0x88) = 0;
    F(u64, s, 0x90) = 0;
    F(u64, s, 0xb0) = 0;
    F(u32, s, 0xb8) = 0;
    F(u64, s, 0xc0) = 0;
    F(u32, s, 0xc8) = 0;
    F(u64, s, 0xd0) = 0;
    F(u64, s, 0xf0) = 0;
    F(u32, s, 0xf8) = 0;
    F(u64, s, 0x100) = 0;
    F(u32, s, 0x108) = 0;
    F(u64, s, 0x110) = 0;
    F(float, s, 0x208) = 1.0f;
    F(u32, s, 0x8c) = 0x20201;
    F(u32, s, 0x98) = 0x600df00d;
    F(u32, s, 0xcc) = 0x20201;
    F(u32, s, 0xd8) = 0x600df00d;
    F(u32, s, 0x10c) = 0x20201;
    F(u32, s, 0x118) = 0x600df00d;
}
