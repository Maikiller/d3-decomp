typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{u64 a,b;}V; void* memcpy(void*,const void*,u64);
u8 f(char**p,V*x,V*y){char*a; if(p && (a=*p)!=0 && PP(a,0xd0)){*x=*(V*)(PP(a,0xd0)+0x48); *y=*(V*)(PP(*p,0xd0)+0x58); return 1;} return 0;}
