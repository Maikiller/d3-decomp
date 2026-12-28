#include <string.h>
typedef unsigned __int64 u64; extern "C" { void sub_140790f60(void*); void sub_14095c790(void*); void sub_140af70a0(void*); }
struct Meta{ void *p; bool have(){ return p!=0; } void clear(){ if(have()) sub_140af70a0(this); } };
struct M{ void *v; Meta m; unsigned bits[1]; unsigned pad; void *a,*b; u64 z; bool has(int i){ return (bits[0]>>i)&1; } };
extern "C" void sub_140ee6510(M *o){ if(o->bits[0]&7){ if(o->has(0)){ if(o->a) sub_140790f60(o->a); } if(o->has(1)){ if(o->b) sub_14095c790(o->b); } o->z=0; } memset(o->bits,0,4); o->m.clear(); }
