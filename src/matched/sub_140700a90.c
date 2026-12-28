typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_140701860(void*); void sub_1406fcb30(void*,void*);
void sub_140700a90(void *a, char *b){ sub_140701860(P(b,0x20)); { u32 n=D(b,0x1c); Q(b,0x20)=0; D(b,0xc)=(u32)((u64)n/40); } sub_1406fcb30(a,b); }
