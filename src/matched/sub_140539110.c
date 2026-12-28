#pragma code_seg(".x")
struct M { ~M(); char d[8]; };
struct N { ~N(); char d[8]; };
extern void F(void *);
extern void operator delete(void *, unsigned __int64);
extern void *vt1, *vt2;
struct D0 { void *vt; __forceinline ~D0() { vt = &vt2; } };
struct D : D0 { M a; char pad[8]; N b; __forceinline ~D() { vt = &vt1; } };
#pragma code_seg()
void *sub_140539110(D *p, unsigned int f)
{
    p->~D();
    if (f & 1) operator delete(p, 0x110);
    return p;
}
