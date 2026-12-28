typedef unsigned long long u64; typedef unsigned u32;
struct E { u32 bit; int key; int pad; int val; };
struct S { char p[0x28]; struct E** v; u64 n; };
int f(struct S* s, int limit, u32 mask){ int acc=limit; u32 i=0; u64 n=s->n; if(n){ struct E** v=s->v; do { struct E* e=v[i]; if(e->key>=limit) break; if(!((mask>>e->bit)&1)){ acc-=e->val; if(acc<0) acc=0; } i++; } while(i<n); } return acc; }
