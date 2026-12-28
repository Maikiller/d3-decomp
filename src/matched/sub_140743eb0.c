#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
void sub_140743eb0(char *a)
{
    I32(a,0xb318) = -1;
    I32(a,0xb31c) = 0;
    U64(a,0xb328) = 0;
    I32(a,0xb330) = 0;
    I32(a,0xb320) = -1;
    U64(a,0xb334) = (unsigned long long)-1;
    U64(a,0xb33c) = (unsigned long long)-1;
    I32(a,0xb344) = -1;
}
