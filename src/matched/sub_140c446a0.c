typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <string.h>
typedef struct{char s[0x2e];} B;
typedef struct{u64 a; u8 p[0x7c]; u32 v84;} VT;
typedef struct{u8 p0[0x120]; B b; u8 p1[0x2e8-0x14e]; VT *vt; u8 p2[0x64c-0x2f0]; int x,y;} O;
typedef struct{u8 p0[0x131c]; B a; u8 p1[0x1354-0x134a]; B c;} P0;
void sub_140c446a0(u8 *s,O *o,const B *c,int d){
 *(B*)(s+0x131c)=o->b;
 if(c&&c->s[0]) *(B*)(s+0x1354)=*c; else s[0x1354]=0;
 *(u64*)(s+0x1388)=o->vt->a;
 *(u32*)(s+0x1390)=o->vt->v84&0x3ffffff;
 *(int*)(s+0x134c)=o->x; *(int*)(s+0x1350)=o->y; *(int*)(s+0x1384)=d; }
