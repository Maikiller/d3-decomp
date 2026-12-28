typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d18950(u8*c,float a,float b,float k,float r){int i;int x=(int)(a*r);F(float,c,0x48c)=a;F(int,c,0x4b0)=x?x:1;for(i=1;i<8;i++){float v=a+b;F(float,c,0x48c+i*4)=v;F(int,c,0x4b0+i*4)=(int)(v*r);b*=k;}}
