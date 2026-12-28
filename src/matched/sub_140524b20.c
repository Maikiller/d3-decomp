#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
void sub_140524b20(char *a, int v)
{
    unsigned fl = U32(a,0x50);
    if (!((unsigned char)(fl >> 9) & 1) || I32(a,0x94) != v) {
        I32(a,0x15c) = 1;
        U32(a,0x50) = fl | 0x200;
        I32(a,0x94) = v;
    }
}
void sub_140524b50(char *a, int v)
{
    unsigned old = U32(a,0x28);
    unsigned n = v ? (old | 0x80) : (old & ~0x80u);
    if (n != old)
        I32(a,0x158) = 1;
    U32(a,0x20) |= 1;
    U32(a,0x28) = n;
}
