#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
int sub_14075bee0(char *a, int b)
{
    return b ? I32(a,0x154) : I32(a,0x150);
}
