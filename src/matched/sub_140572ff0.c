struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int f20(); char p[0x128]; void* a; void* b; };
int sub_1406e9eb0(O*);
static __forceinline bool g(O* o){ return !sub_1406e9eb0(o) && o->f20() && o->a && o->b; }
int sub_140572ff0(O* o){ if(g(o)) return 1; return 0; }
