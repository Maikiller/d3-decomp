/* 0x140bae9e0 */
typedef unsigned __int64 u64;typedef __int64 i64;typedef unsigned u32;typedef unsigned short u16;typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(char*)((char*)(p)+(o)))
#define VQ(p,o) (*(volatile u64*)((char*)(p)+(o)))
#define VD(p,o) (*(volatile int*)((char*)(p)+(o)))
#define VB(p,o) (*(volatile char*)((char*)(p)+(o)))
#define VW(p,o) (*(volatile u16*)((char*)(p)+(o)))
typedef struct{u32 k;char p[20];}E;typedef struct{u32*b;E*e;u32*n;u64 x;u32 nb;}M;typedef struct{u32 i;u32*p;}R;R*sub_140bae9e0(M*m,R*r,u32*k){u32 h=*k;h^=h>>16;h*=0x85ebca6b;h^=h>>13;h*=0xc2b2ae35;u32*p=&m->b[((h>>16)^h)&(u64)(u32)(m->nb-1)];u32 i;for(i=*p;i!=-1;i=*p){if(m->e[i].k==*k)break;p=&m->n[i];}r->i=i;r->p=p;return r;}
