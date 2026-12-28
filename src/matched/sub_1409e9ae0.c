typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
typedef struct{char pad[0x7c];int n;u8 a[0x100];u8 b[0x100];}S;
void sub_1409e9ae0(S *s)
{
 int i;
 s->n=0;
 for(i=0;i<0x100;i++)
  if(s->a[i]) s->b[i]=(u8)s->n++;
}
