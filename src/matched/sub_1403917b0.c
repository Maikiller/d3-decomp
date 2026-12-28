typedef long long i64;
struct C; struct VT { int (*fn[0x67])(struct C*); };
struct C { struct VT* vt; };
struct O; typedef void (*Fn)(struct O*,void*,int,int);
struct OVT { Fn fn[0x20]; }; struct O { struct OVT* vt; };
struct N { char p[0x18]; void* v; };
void f(struct C* c, struct N* n){ int k=c->vt->fn[0x330/8](c); char* b=(char*)c+k*(i64)0x30a0; if(*(struct N**)(b+0x348)!=n){ struct O* o=*(struct O**)(b+0x908); *(struct N**)(b+0x348)=n; if(!n) o->vt->fn[0x98/8](o,0,0x39,0); else o->vt->fn[0x98/8](o,n->v,0x39,0); } }
