struct P { virtual void v0(); virtual void v1(); virtual int a(); virtual void v3(); virtual int b(void*); };
static __forceinline bool g(P* o,void* i){ return o->a() || o->b(i); }
int sub_14051e5c0(P* o,void* i){ if(g(o,i)) return 1; return 0; }
