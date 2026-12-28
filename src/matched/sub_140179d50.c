typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_1401798d0(void*); void sub_140c15950(void*); void sub_140175be0(void*); void sub_140175470(void*, u64);
#pragma code_seg(".aux")
struct B { char c[0xa8]; __forceinline ~B() { sub_1401798d0(this); } };
struct Arr { void *p; char q[8]; i64 cap; __forceinline ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct M2 { char c[0x28]; __forceinline ~M2() { sub_140c15950(this); } };
struct D : B { Arr a; char g[0x10]; M2 m; __forceinline ~D() {} };
#pragma code_seg()
D *sub_140179d50(D *p, unsigned f)
{
    p->~D();
    if (f & 1) sub_140175470(p, 0xf8);
    return p;
}
