#include <string.h>
#include <algorithm>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64; typedef unsigned char u8; typedef unsigned short u16;
#pragma code_seg(".aux")
static __forceinline int mn(int a,int b){return b<a?b:a;} struct E{char p[0xc]; int v; __forceinline void c(){ v=mn(1,v);} }; struct S{E e[8];};
#pragma code_seg()
void f(S* s){ for(int i=0;i<8;i++) s->e[i].c(); }