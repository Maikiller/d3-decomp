#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
int sub_140762f80(const char *a, const char *b)
{
    int r = 0;
    int v = I32(a,0x16c);
    if (v != -1) {
        r = v == I32(b,0x16c);
        if (v == I32(b,0x170))
            r = 1;
    }
    v = I32(a,0x170);
    if (v != -1) {
        if (v == I32(b,0x16c))
            r = 1;
        if (v == I32(b,0x170))
            r = 1;
    }
    v = I32(a,0x174);
    if (v != -1 && I32(b,0x174) != -1 && v != I32(b,0x174))
        r = 1;
    return r;
}
