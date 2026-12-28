typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void *sub_14072f7f0(char *o){ u32 i; void *n; if(F(u32,o,0xc)==0) return 0; for(i=0;i<F(u32,o,0x20);i++){ n=F(void**,o,0x18)[(int)i]; if(n) goto f; } n=0; f: return n; }
