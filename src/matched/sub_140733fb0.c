typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef void *(*fn)(int*,int); void *sub_140733fb0(char *o, fn f){ int *p=(int*)(o+0x2c); if(*p!=-1) return f(p,0); return (void*)f; }
