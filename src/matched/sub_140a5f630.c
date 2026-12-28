typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define up(c) ((u8)((u8)((c)-'a')<=25?(c)-32:(c)))
u8 sub_140a5f630(u8 *a,u8 *e,u8 *b){ for(;a!=e;a++,b++){ u8 y=up(*b); if(up(*a)!=y) return 0; } return 1; }
