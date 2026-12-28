typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
void sub_1401f06b0(void *self, float *a, float *s, float *b, float *o)
{
 float x=a[0]+b[0], y; o[0]=x; y=a[1]+b[1]; o[1]=y; o[2]=x+s[0]; o[3]=y+s[1];
}
