typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#pragma code_seg(".hlp")
static __forceinline int c5(int x){ return x==1; }
static __forceinline int c4(int x){ if(x==37) return 1; return c5(x); }
static __forceinline int c3(int x){ if(x==2) return 1; return c4(x); }
static __forceinline int c2(int x){ if(x==4) return 1; return c3(x); }
static __forceinline int c1(int x){ if(x==5) return 1; return c2(x); }
#pragma code_seg()
int sub_1401e6750(void *o, int x)
{
 if(x==9) return 1; return c1(x);
}
