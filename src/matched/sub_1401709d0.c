typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1401709d0(char*p){u32 limit=0xffffffff-D(p,8); u32 l2=D(p,0x1c)-D(p,0x18); if(l2<limit) limit=l2; l2=D(p,0x10)-D(p,8);
 if(l2<=D(p,0x5c)){ if(l2>0) l2=1;} else l2-=D(p,0x5c); if(l2<limit) limit=l2;
 { u32 ll=D(p,0x10)-D(p,8); if(ll>D(p,0x20)) ll=D(p,0x20); D(p,0x14)=ll; } D(p,0xc)=D(p,8)+limit; }
