typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_1406ecad0(u32 *s, int b, u32 c, u32 d, u32 r){ if(!b && r==s[4]){ if(r){ s[2]+=c*60/r; s[3]+=(s[2]-s[3])*r/3000*3000/r; } } else { s[2]=s[1]; s[3]=s[1]; s[4]=r; } }
