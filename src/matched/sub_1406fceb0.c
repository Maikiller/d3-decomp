typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{int v; u16 next; u8 pad[0x1a];}E;
void sub_1406fceb0(char *p, E *e){ u16 i=*(u16*)e; if(e->v==-1) return; e->v=-1; e->next=F(u16,p,0x112); F(u32,p,0x114)++; F(u16,p,0x112)=i; if(i==F(u16,p,0x108)){ do{ e--; F(u16,p,0x108)--; } while(F(u16,p,0x108)!=0xffff && e->v==-1); } F(u32,p,0x10c)--; }
