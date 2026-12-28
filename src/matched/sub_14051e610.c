struct P { virtual void v0(); virtual void v1(); virtual void v2(); virtual int a(); virtual void v4(); virtual int b(int); };
static __forceinline bool g(P* o,int i){ return o->a() || o->b(i); }
int sub_14051e610(P* o,int i){ if(g(o,i)) return 1; return 0; }
