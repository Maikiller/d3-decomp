typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{u64 a,b;}X;
void sub_14015c4a0(char**p,u64 v){if(*p) Q(*p,0x98)=v;}
void sub_14015c4b0(char*p,u32 i,X*v){char*t=P(p,0x288); if(t){ if(B(p,0x134)&0x40) ((X*)P(t,0xb0))[i]=*v;} else *(X*)(P(p,0x298)+(u64)i*0x3a+0x28)=*v;}
