typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
int sub_1401e2a10(u32 *c, u32 i, float *o)
{
 if(i<c[0]){ *o=(float)(u64)i/(float)(u64)c[0]; return 0; }
 if(i<c[1]){ *o=1.0f; return 1; }
 if(i<c[2]){ *o=(float)(c[2]-i)/(float)(c[2]-c[1]); return 2; }
 *o=0.0f; return 3;
}
