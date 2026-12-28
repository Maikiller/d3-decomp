#include <string.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64;
#pragma code_seg(".aux")
struct M{char p0[0x10]; int base; char p1[0x1c]; u32 has; int cached; __forceinline bool h(int i)const{return (has>>i)&1;} int f();};
#pragma code_seg()
int M::f(){ int t=0; if(has&0xffu){ if(h(0)) t+=5; if(h(1)) t+=5; if(h(2)) t+=5; if(h(3)) t+=5; } t+=base; cached=t; return t; }