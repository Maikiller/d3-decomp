/* 0x140b88340 */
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
#include <string.h>
#pragma intrinsic(memcmp)
typedef struct{u64 a;u8 b;char p[87];}E96;typedef struct{u32*h;E96*e;u32*n;}M96;
typedef struct{u64 a;u8 b;char p[47];}E56;typedef struct{u32*h;E56*e;u32*n;}M56;
u32 sub_140b88340(M96*m,u64*k,u32 b){u32 i;if(!m->h)return -1;for(i=m->h[b];i!=-1;i=m->n[i]){if(memcmp(&m->e[i],k,9)==0)break;}return i;}
u32 sub_140b883a0(M56*m,u64*k,u32 b){u32 i;if(!m->h)return -1;for(i=m->h[b];i!=-1;i=m->n[i]){if(memcmp(&m->e[i],k,9)==0)break;}return i;}
