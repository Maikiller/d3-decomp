typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{int v; u8 pad[0x1c];}E;
E *sub_1406fd130(char *p, int h){ E *e; if(h!=-1){ if((u16)h<F(u32,p,0x100)){ e=&F(E*,p,0x120)[(u16)h]; if(e->v!=h) e=0; return e; } } return 0; }
