void sub_14042d860(void *); void sub_14017db80(void *); void sub_14037e8b0(void *); void sub_140175470(void *, unsigned __int64);
#pragma code_seg(".aux")
struct B { char c[0x248]; __forceinline ~B() { sub_14037e8b0(this); } };
struct N { char c[0x20]; __forceinline ~N() { sub_14017db80(this); } };
struct M1 { char c[1]; __forceinline ~M1() { sub_14042d860(this); } };
struct M { M1 m; __forceinline ~M() {} };
struct D : B { N n; M m; __forceinline ~D() {} };
#pragma code_seg()
D *sub_14042d930(D *p, unsigned f)
{
    p->~D();
    if (f & 1) sub_140175470(p, 0x2d8);
    return p;
}
