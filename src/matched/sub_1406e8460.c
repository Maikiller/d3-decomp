typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{int t; int pad[3]; int n; int pad2;}E; typedef struct{E *p; u64 n;}A;
int sub_1406e8460(A *a){ int r=4; E *e; for(e=a->p;e!=a->p+a->n;++e){ switch(0){default: if(e->t==7) r+=e->n*6; else if(e->t==8) r+=e->n*2; else if(e->t==9) r+=e->n*3; else if(e->t==10) r+=e->n*8; else if(e->t==11) r+=e->n;} } return r; }
