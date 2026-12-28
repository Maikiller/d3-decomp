typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#include <string.h>
struct L{L *next,*prev;};
#pragma code_seg(".aux")
struct O{__forceinline O(){} ~O();};struct S:O{__forceinline S(){char *t=(char*)this;memset(t+0x10,0,0x80);AT(u64,t,0)=0;L *n=(L*)(t+8);n->next=n;n->prev=n;AT(u8,t,0x18)=1;AT(u32,t,0x1c)=0xffffffff;AT(u8,t,0x70)=0;AT(u64,t,0x80)=0;}};inline void *operator new(size_t,void*p){return p;}
#pragma code_seg()
S *sub_140bbb650(void *t){return new(t)S;}
