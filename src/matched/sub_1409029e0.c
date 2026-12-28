typedef unsigned __int64 u64;
struct Str {
    char *ptr; u64 len; u64 cap; char buf[16];
    __forceinline Str() { len = 0; ptr = buf; cap = 0x800000000000000fULL; buf[0] = 0; }
    ~Str();
};
struct Vec {
    u64 x, y, z;
    __forceinline Vec() : x(0), y(0), z(0) {}
    ~Vec();
};
extern void *vt_140fce128;
struct S {
    u64 a;
    void *vt;
    u64 pad0[2]; int c;
    Str s1, s2, s3;
    Vec v; char f; int g;
    S();
};
S::S() : a(0), vt(&vt_140fce128), c(0), f(0), g(0) {}
