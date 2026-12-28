typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_14015bf20(char*p,u32 i,u32 v){char*t=P(p,0x288); if(t){ if(D(p,0x134)&0x80) ((u32*)P(t,0x98))[i]=v;} else D(P(p,0x298)+(u64)i*0x3a,0x24)=v;}
