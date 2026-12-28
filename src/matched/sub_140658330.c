struct S { int a[4]; };
struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual S v4(); };
bool sub_1406e9e30(S*); bool sub_1406e81e0(void*, S*);
static __forceinline bool g(O* o, void* b){ S s = o->v4(); return !sub_1406e9e30(&s) && sub_1406e81e0(b,&s); }
int sub_140658330(O* o, void* b){ if(g(o,b)) return 1; return 0; }
