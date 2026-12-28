typedef long long i64;
struct E { char p[0xc]; int id; };
struct C; struct VT { int (*fn[0x67])(struct C*); };
struct C { struct VT* vt; };
struct E* f(struct C* c, int i){ i64 ix=i; int k=c->vt->fn[0x330/8](c); struct E* t=*(struct E**)((char*)c+k*(i64)0x30a0+0x3368); if(t){ struct E* e=&t[ix]; return e->id==-1?0:e; } return 0; }
