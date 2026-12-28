typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_14015c670(char*p,u32 i,u64 v){char*t=P(p,0x288); if(t){ if(D(p,0x134)&0x100) ((u64*)P(t,0x80))[i]=v;} else Q(P(p,0x298)+(u64)i*0x3a,0x1c)=v;}
