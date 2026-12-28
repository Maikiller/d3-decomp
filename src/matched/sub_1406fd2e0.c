typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern u64 g_141704c30, g_141704c38;
extern u32 g_141704c40, g_141704c44;
void f(char *o, u32 h, int b, void *unused, u32 n)
{
    if (n) {
        char *s;
        if (b) s = F(char *, F(char *, o, 0x18), 0x120) + (u64)(u16)h * 0x20;
        else s = F(char *, F(char *, o, 0x20), 0x120) + (u64)(h & 0x3ffff) * 0x18;
        if (F(u32, o, 0x28) & 0x400) {
            g_141704c30 += (u64)n - F(u32, s, 8);
            g_141704c40 += n - F(u32, s, 8);
        }
        if (F(u32, o, 0x28) & 0x800) {
            g_141704c38 += (u64)n - F(u32, s, 8);
            g_141704c44 += n - F(u32, s, 8);
        }
        F(u32, o, 0x84) += n - F(u32, s, 8);
        F(u32, s, 8) = n;
    }
}
