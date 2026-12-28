typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef struct { int type; int f4; int f8; int fc; int f10; int f14; int f18; int f1c; } E;
int sub_1401f1940(char *c, int idx, int flag)
{
 int i;
 if(idx>=0) for(i=I(c,0x30)-1;i>=0;i--){ E *e=((E**)Q(c,0x28))[i];
  if(e->f14<idx){ if(!flag && e->type==6 && e->f1c==10) break; if((u32)(e->type-8)<=1) return i; } }
 return -1;
}
