#pragma code_seg(".x")
struct M { ~M(); char d[8]; };
extern void F(void *);
extern void operator delete(void *, unsigned __int64);
struct Base { virtual __forceinline ~Base() {} };
struct Mid : Base { char p0[0x18]; M m; char pm[8]; void *h; char p1[8]; __int64 n; virtual __forceinline ~Mid() { if (n >= 0) F(h); } };
struct D : Mid { virtual __forceinline ~D() {} };
#pragma code_seg()
void *sub_1408f3c30(D *p, unsigned int f)
{
    p->D::~D();
    if (f & 1) operator delete(p, 0x70);
    return p;
}
