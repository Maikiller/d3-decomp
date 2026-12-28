#pragma code_seg(".x")
struct M { ~M(); char d[8]; };
struct N { ~N(); char d[8]; };
extern void F(void *);
extern void operator delete(void *, unsigned __int64);
extern void *vt1, *vt2;
struct D0 { void *vt; __forceinline ~D0() { vt = &vt2; } };
struct D : D0 { char p0[0x18]; M m; char pm[8]; void *h; char p1[8]; __int64 n; __forceinline ~D() { vt = &vt1; if (n >= 0) F(h); } };
#pragma code_seg()
void *sub_1408f3b50(D *p, unsigned int f)
{
    p->~D();
    if (f & 1) operator delete(p, 0x60);
    return p;
}
