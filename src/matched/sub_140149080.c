typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
s64 sub_140149080(char*c,s64 i){int n=*(int*)(P(P(c,8),0x90)+0xb4); if(n && i>0) return ((i-1)/n+1)<<4; return 0;}
s64 sub_1401490b0(char*c,s64 i){char*t=P(c,8); int n=*(int*)(P(t,0x90)+0xb4); s64 o; if(n) o=(i/n)<<4; else o=0; return (s64)(Q(t,8)+o);}
