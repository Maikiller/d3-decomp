#define U8(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define U16(p,o) (*(unsigned short*)((char*)(p)+(o)))
#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
#define U64(p,o) (*(unsigned long long*)((char*)(p)+(o)))
#define F32(p,o) (*(float*)((char*)(p)+(o)))
#define PTR(p,o) (*(char**)((char*)(p)+(o)))
void sub_140751d20(char *a)
{
    I32(a,0x34) = -1;
    I32(a,0xec) = 0;
    I32(a,0x30) = 0;
    U64(a,0x18) = 0;
    U64(a,0x38) = 0;
    U64(a,0x40) = 0;
    U64(a,0x48) = 0;
    I32(a,0x50) = 0;
    I32(a,0x5c) = 0;
    U64(a,0x78) = 0;
    U64(a,0x80) = 0;
    U64(a,0x8c) = 0;
    U64(a,0xa0) = 0;
    U64(a,0xb8) = 0;
    I32(a,0xc0) = 0;
    U16(a,0xc4) = 0;
    U64(a,0xc8) = 0;
    U64(a,0x54) = 1;
    I32(a,0x88) = -1;
    U64(a,0x94) = (unsigned long long)-1;
    I32(a,0x9c) = -1;
    I32(a,0xe8) = -1;
    *(void * volatile *)(a + 0x10) = 0;
}
