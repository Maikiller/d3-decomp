typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{u64 a,b;}X;
void sub_14015d450(char*p){I(p,0x38)=(I(p,0x30)-1+I(p,0x2c))/I(p,0x2c);}
void sub_14015d460(char*p,u32 i,char*s){char*d=P(p,0x298)+(u64)i*0x3a; Q(d,0)=Q(s,0); Q(d,8)=Q(s,8); Q(d,0x10)=Q(s,0x10); D(d,0x18)=D(s,0x18); Q(d,0x1c)=Q(s,0x1c); D(d,0x24)=D(s,0x24); *(X*)(d+0x28)=*(X*)(s+0x28); B(d,0x38)=B(s,0x38); B(d,0x39)=B(s,0x39);}
