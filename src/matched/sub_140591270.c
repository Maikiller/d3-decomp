struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct V : D { void * volatile p; int n; int buf; __forceinline V() { n = 0; p = &buf; p = 0; } };
struct W : D { V v; __forceinline W() {} };
#pragma code_seg()
void sub_140591270(void *w)
{
    new (w) W;
}
