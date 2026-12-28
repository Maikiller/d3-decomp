typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct O O; struct V{void (*d)(O*,int);}; struct O{struct V*v;};
void sub_1401477a0(char**p){ if(*p){ O*o=(O*)P(*p,0x68); if(o) o->v->d(o,1); Q(*p,0x68)=0; } }
