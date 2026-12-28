extern "C" void __nop(void);
#pragma intrinsic(__nop)
#pragma code_seg(".x")
struct S { char p[0x60]; void *h; };
extern void *g1;
extern S *F(void *, int, int);
extern int G(void *, int);
extern "C" void H(void *, S **);
__forceinline void rel(S *s) { H(g1, &s); }
struct Ref { S *p; __forceinline Ref(S *s) : p(s) {} __forceinline ~Ref() noexcept(false) { rel(p); } };
#pragma code_seg()
#pragma code_seg(".x")
static __forceinline int inner(int id)
{
    Ref s(F(g1, id, 0));
    int r = G(s.p->h, 0x14000);
    __nop();
    return r == 2;
}
#pragma code_seg()
int sub_1408f74b0(void *a, int *b)
{
    return inner(*b);
}
