typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_1406ecb30(u32 *s, int now, u32 *a, u32 *b, u32 r){ int d=now-(int)s[0]; u32 v,x; if(d<0) d=0; else if(d>10000) d=10000; s[0]=now; s[1]+=d; if(r!=s[4]){ *b=r/60; *a=r*3000/3600; return; } x=s[1]-s[2]; v=x>0?x:0; v=v*r/60; *a=v; if(v){ *b=(v*60/r - s[3] + s[2])*r/3000; return; } *b=0; }
