typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
void f(char*p,int o){ if(*(u64*)(p+o)==0){ char*n=p+8; char*x=*(char**)n; while(x){ *(u64*)(p+o)=*(u64*)(x+o); p=*(char**)n; n=p+8; x=*(char**)n; } *(u64*)(p+o)=0; } }
