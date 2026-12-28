typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_140175490(void*,int);
void sub_14059bba0(void *a, char *p){ sub_140175490(p,0x50); D(p,0xc)=1; D(p,0x10)=0xc0400000; D(p,0x30)=0xffffffff; D(p,0x34)=0xb4; Q(p,0x38)=0x78; D(p,0x40)=0xffffffff; D(p,0x44)=0xb4; Q(p,0x48)=0x78; }
