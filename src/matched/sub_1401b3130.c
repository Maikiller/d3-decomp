typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1401756f0(void*,int); void sub_1401b4370(void*); void sub_1406fcb30(void*,void*);
void sub_1401b3130(void *a, char *b){ sub_1401756f0(*(void**)(b+0x238),0); *(u64*)(b+0x238)=0; sub_1401b4370(b+0x240); sub_1406fcb30(a,b); }
