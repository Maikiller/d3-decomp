typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#include <xmmintrin.h>
typedef struct { u64 off; u64 st; } pos_t;
pos_t *sub_1401beb20(char *c, pos_t *r, pos_t *p, int mode)
{
 u64 n=Q(c,0x28)-Q(c,0x20);
 if(n>Q(c,0x40)){ ((char*)Q(c,0x38))[n]=0; Q(c,0x40)=n; }
 if(mode&8){ u64 x=Q(c,8)+p->off; if(x>Q(c,0x18)) goto fail; Q(c,0x10)=x; }
 if(mode&0x10){ u64 y=p->off+Q(c,0x20); if(y>Q(c,0x30)) goto fail; Q(c,0x28)=y; }
 _mm_storeu_ps((float*)r,_mm_loadu_ps((float*)p)); return r;
fail:
 r->off=(u64)-1; return r;
}
