#include <algorithm>
typedef unsigned long long u64; struct E{char a[0xc0]; u64 v; char p[0x38];}; struct F{u64 m; F(u64 v):m(v){} __forceinline void operator()(E&e){ e.v=(std::max)(m,e.v);} }; F f(E*first,E*last,F fn){ for(;first!=last;++first) fn(*first); return fn;}
