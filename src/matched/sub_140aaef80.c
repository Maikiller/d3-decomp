#include <string.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64;
#pragma code_seg(".aux")
struct M{char p0[0x30]; u32 has; char p1[0xc]; u64 a; u64 b; __forceinline bool ha()const{return (has>>1)&1;} __forceinline bool hb()const{return (has>>2)&1;}}; struct O{u64 v; bool h; __forceinline O(u64 x):v(x),h(true){}};
static __forceinline void st(u64& d,bool& h,u64 v){ d=v; if(!h) h=true; }
#pragma code_seg()
struct S{char p[0xc0]; u64 x; bool hx; char p1[7]; O o; void f(const M& m);}; void S::f(const M& m){ if(m.ha()){ st(x,hx,m.a); } if(m.hb()) o=O(m.b); }