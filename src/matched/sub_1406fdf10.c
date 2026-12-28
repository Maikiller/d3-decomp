typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{int v; u8 pad[0x14];}E;
E *sub_1406fdf10(char *p, u32 *i, E **e){ if(*i==0x3ffff){ *i=0; *e=F(E*,p,0x120); } else { (*e)++; (*i)++; } if(F(u32,p,0x108)!=0x3ffff && *i<=F(u32,p,0x108)){ do{ E *x=*e; if(x->v!=-1) return x; *e=x+1; (*i)++; }while(*i<=F(u32,p,0x108)); } return 0; }
