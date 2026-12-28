typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{int v; u8 pad[0x14];}E;
E *sub_1406fd100(char *p, int h){ u32 i; E *e; if(h!=-1){ i=h&0x3ffff; if(i<F(u32,p,0x100)){ e=&F(E*,p,0x120)[i]; if(e->v!=h) e=0; return e; } } return 0; }
