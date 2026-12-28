#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
void sub_140751e50(char *a)
{
    U64(a,0x10) = 0;
    U64(a,0x18) = 0;
    U64(a,0x20) = 0;
    U64(a,0x28) = 0;
    U64(a,0x30) = 0;
    U64(a,0x38) = 0;
    U64(a,0x40) = 0;
    U64(a,0x48) = 0;
}
