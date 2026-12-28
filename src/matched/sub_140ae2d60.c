#include <string.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64; typedef unsigned char u8; typedef unsigned short u16;
struct N{u64 pc; N* l; N* r;};
#pragma code_seg(".aux")
static __forceinline N* par(N* n){return (N*)(n->pc&~1ull);} static __forceinline N* nx(N* a){ N* m=a->r; N* x=a; if(m){ x=m; while(x->l) x=x->l; return x; } m=par(x); while(x==m->r){ x=m; m=par(x);} if(x->r!=m) x=m; return x; } struct It{N* n; __forceinline It& operator++(){ n=nx(n); return *this;} __forceinline bool operator!=(const It&o)const{return n!=o.n;}};
#pragma code_seg()
u64 f(It a,It b){ u64 c=0; for(;a!=b;++a) ++c; return c; }