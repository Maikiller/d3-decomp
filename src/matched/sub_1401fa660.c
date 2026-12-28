typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef struct { int type; int f4; int f8; int fc; int f10; int f14; int f18; int f1c; } E;
int sub_1401fa660(char *c, int pos, int ia, int ib)
{
 u32 i;
 if(B(c,0xc58)&0x10) for(i=0;i<Q(c,0xa90);i++){ E *e=((E**)Q(c,0xa88))[i];
  if(e->type==4){ int s=e->f8; int a= ia ? pos>=s : pos>s; int end=s+e->f10; int b= ib ? pos<=end : pos<end;
   if(a && b) return i; } }
 return -1;
}
