struct V { int x,y,z; };
struct E { char pad[0xc]; V v; char pad2[0xe8]; };
struct Fn { V v; void operator()(E& e) const { e.v.x=v.x; e.v.y=v.y; e.v.z=v.z; } };
Fn f(E* a, E* b, Fn fn){ for(;a!=b;++a) fn(*a); return fn; }
