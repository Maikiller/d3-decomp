#include <string.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64; typedef unsigned char u8; typedef unsigned short u16;

#pragma code_seg(".aux")
struct P{int b,c,d; __forceinline P& operator=(const P&o){b=o.b;c=o.c;d=o.d;return *this;}}; struct E{int a; P p; u64 q; __forceinline E& operator=(const E&o){a=o.a;p=o.p;q=o.q;return *this;}};
#pragma code_seg()
E* f(E* first,E* last,E* dest){ for(;first!=last;++dest,++first) *dest=*first; return dest; }