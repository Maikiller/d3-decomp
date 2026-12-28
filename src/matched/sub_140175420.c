typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u32 sub_140175420(u32 v){u32 h=0x811c9dc5; h=(h^(u8)v)*0x1000193; h=(h^(u8)(v>>8))*0x1000193; h=(h^(u8)(v>>16))*0x1000193; h=(h^(v>>24))*0x1000193; return h;}
