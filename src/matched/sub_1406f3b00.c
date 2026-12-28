typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1406f3b00(char **p, int adv){ char *s=*p; if(s[0]=='|' && s[1]=='h'){ if(adv) *p=s+2; return 1; } return 0; }
