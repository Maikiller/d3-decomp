typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
int sub_1408f4260(float *v,float *mn,float *mx)
{
 float l=v[0]-mn[0], r=mx[0]-v[0], t=v[1]-mn[1], b=mx[1]-v[1];
 float x=r<l?r:l, y=b<t?b:t;
 if(x<y){
  v[0]=l<r?mn[0]:mx[0];
  return (l<r?0:1)+1;
 }
 if(t<b){ v[1]=mn[1]; return 3; }
 v[1]=mx[1]; return 4;
}
