typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
void* sub_14089fbc0(char *s,float *pt)
{
 u32 i,n=U(s,0x78);
 for(i=0;i<n;i++){
  float *r=(float*)((void**)(s+0x80))[i];
  if(pt[0]>=r[6] && pt[0]<=r[8] && pt[1]>=r[7] && pt[1]<=r[9]) return r;
 }
 return 0;
}
