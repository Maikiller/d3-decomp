struct P { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int f38(); };
struct O { void* a; P* p; }; void* sub_1405e44f0(O*); bool sub_140e06b90(void*);
static __forceinline bool g(O* o){ return o->p->f38() && sub_140e06b90(sub_1405e44f0(o)); }
int sub_1405ed6e0(O* o){ if(g(o)) return 1; return 0; }
