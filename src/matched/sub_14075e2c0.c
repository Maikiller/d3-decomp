#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
int sub_14075e2c0(char *a, unsigned *m)
{
    int i;
    unsigned *p = *(unsigned**)(a + 0x28);
    for (i = 0; i < 5; i++)
        if ((p[i] & m[i]) != m[i])
            return 0;
    return 1;
}
