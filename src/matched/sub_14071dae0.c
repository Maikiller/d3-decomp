typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#include <string.h>
#pragma intrinsic(strlen)
char *sub_14071dae0(char **p, u32 *left, u32 *ok){ char *s; int n; if(!(*left>0)){ *ok=0; return 0; } *ok=1; s=*p; n=(int)strlen(s)+1; *left-=n; *p+=n; return s; }
