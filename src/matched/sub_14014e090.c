#pragma code_seg(".x")
typedef __int64 i64;
struct A { char p[16]; }; struct B { char p[58]; }; struct C { char p[16]; };
template<class T> struct V { T *b, *e; __forceinline i64 size() const { return e - b; } };
struct T { char p0[0x54]; unsigned short w; char p1[0x288-0x56]; i64 busy; char p2[8]; V<B> a; char p3[8]; V<A> b; char p4[0x348-0x2c0]; V<C> c; char p5[0x3a8-0x358]; i64 u, v; __forceinline i64 used() const { return c.size() * 262 + (b.size() + 0x1000) * 16 + a.size() * 58; } __forceinline i64 cap() const { return w ? 0xffffffffffffLL : 0xffffffffLL; } };
#pragma code_seg()
i64 f(T *t) { if (t->busy) return -1; return t->cap() - t->used() - t->v - t->u; }
