typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u8 f(char*s,u64*off,int*len){u64 end=Q(PP(s,8),0x10); u64 o=*off; if(o>=end){*off=end; *len=0; return 1;} if(o+*len>end) *len=(int)end-(int)o; return 1;}
