typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{u32 a,b;}P; typedef union{u64 q; P p;}U; typedef struct N{struct N *next; u64 v;}N;
P *sub_14071da30(char *o, P *r){ u32 i; N *n; U t; if(!F(u32,o,0x1c)){ r->a=0x30; r->b=0xfffffffe; return r; } for(i=0;i<F(u32,o,0x30);i++){ n=F(N**,o,0x28)[(int)i]; if(n) goto f; } n=0; f: t.q=n->v; r->a=t.p.a; r->b=((volatile U*)&t)->p.b; return r; }
