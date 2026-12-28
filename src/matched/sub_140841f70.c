typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
u8 sub_140841f70(int a)
{
 switch(a){case 1: case 4: case 5: case 8: case 9: return 1;}
 return 0;
}
