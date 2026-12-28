struct Str { Str(); Str(const Str&); ~Str(); void* p; };
struct R { int v; bool b; };
struct O { virtual void v0(); virtual void v1(); virtual Str make(int); virtual void v3(); virtual void v4(); virtual R get(); Str f(); };
Str O::f(){ R r=get(); if(!r.b) return Str(); return make(r.v); }
