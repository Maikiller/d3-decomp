typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
extern char*S; void g(void*); void h(void*,const char*,u64); u64 strlen(const char*);
#pragma intrinsic(strlen)
void f(void*p){const char*s; u64 n; g(p); s=S; n=(u64)-1; do n++; while(s[n]); h(p,s,n);}
