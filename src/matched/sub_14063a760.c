#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64;
struct N{N* p0; N* l; N* r; u32 key; int val;};
#pragma code_seg(".aux")
struct It{N* n;}; struct Map{N* root; __forceinline It lower_bound(const u32& k){ N* c=root; N* e=(N*)&root; while(c){ if(!(c->key<k)){ e=c; c=c->l;} else c=c->r;} It i={e}; return i;} __forceinline It find(const u32& k){ It i=lower_bound(k); if(i.n!=(N*)&root && !(k<i.n->key)) return i; It e={(N*)&root}; return e;}}; struct S{char p[0x5e8]; Map m;};
#pragma code_seg()
bool f(S* s,u32 k,int* out){ It i=s->m.find(k); if(i.n!=(N*)&s->m){ *out=i.n->val; return true;} return false; }