#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
char * sub_140753520(char *a)
{
    I32(a,0) = -1;
    U64(a,8) = 0;
    I32(a,0x1c) = 0;
    I32(a,0x24) = 0;
    I32(a,0x40) = 0;
    I32(a,0x48) = 0;
    I32(a,0x10) = 1;
    U64(a,0x14) = (unsigned long long)-1;
    I32(a,0x20) = -1;
    I32(a,0x44) = -1;
    U64(a,0x28) = (unsigned long long)-1;
    U64(a,0x30) = (unsigned long long)-1;
    U64(a,0x38) = (unsigned long long)-1;
    return a;
}
