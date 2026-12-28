struct R { int v; bool b; };
struct Q { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual R get(void*); };
struct M { char p[0x68]; Q* q; };
struct O; struct VT { char p[0x118]; void (*f)(O*, int, void*); };
struct O { VT* vt; M* m; };
struct CB { void (*fn)(int, void*); void* x; char d[1]; };
void sub_140648eb0(O* o, void* a, CB* c){ R r=o->m->q->get(a); if(!r.b){ if(c->fn) c->fn(0x138c, c->d); } else o->vt->f(o,r.v,c); }
