typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1407399b0(char *p){ int v=F(int,p,0x1c4); if(v==-1) v=F(int,p,0x1c8); return v; }
