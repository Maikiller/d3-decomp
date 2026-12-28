typedef long long i64;
struct D { char p[0x18]; i64 a; i64 b; };
struct C { char p[0x20]; struct D* d; };
struct It { char p[0x18]; struct C* c; char q[0x28-0x20]; };
extern __declspec(dllimport) int dummy;
extern struct It* g1; extern struct C* g2;
struct Key { char p[0x18]; i64 a; i64 b; };
struct It* f(struct It* first, struct It* last, struct Key* k){
 for(; first!=last; ++first){ struct C* c=first->c; struct D* d; if(!c) c=g1->c; d=c->d; if(!d) d=g2->d; if(d->a==k->a && d->b==k->b) break; }
 return first; }
