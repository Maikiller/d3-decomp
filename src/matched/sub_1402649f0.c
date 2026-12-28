typedef unsigned __int64 u64;
struct Sz { u64 a; __forceinline Sz() : a(8) {} ~Sz(); };
struct Map : Sz { u64 b; u64 c; float d; __forceinline Map() { c = 0; b = 0; d = 1.0f; } ~Map(); };
struct LB { u64 a; __forceinline LB() : a(0) {} ~LB(); };
struct L : LB { L *p; L *n; u64 c, d; __forceinline L() { p = this; n = this; c = 0; d = 0; } ~L(); };
struct LW { L l; __forceinline LW() {} ~LW(); };
struct S {
    virtual void f();
    Map m1; Map m2; LW l; Map m3;
    S();
};
S::S() {}
