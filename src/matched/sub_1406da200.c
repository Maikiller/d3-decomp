typedef unsigned __int64 u64;
extern void *vt_1410780c8;
struct Sz { u64 a; __forceinline Sz() : a(8) {} ~Sz(); };
struct Map : Sz {
    u64 b; u64 c; float d;
    __forceinline Map() { c = 0; b = 0; d = 1.0f; }
    ~Map();
};
struct S {
    virtual void f();
    u64 p; u64 x, y, z;
    Map m1; Map m2;
    char flag; char pad[0x2f];
    S(u64 p);
};
S::S(u64 pp) : p(pp), x(0), y(0), z(0), flag(1)
{
    *(u64*)((char*)this+0x6c) = 0;
    *(u64*)((char*)this+0x78) = 0;
    *(u64*)((char*)this+0x80) = 0;
    *(u64*)((char*)this+0x88) = 0;
    *(u64*)((char*)this+0x90) = 0;
}
