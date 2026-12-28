struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct V : D { void * volatile p; int n; int buf; __forceinline V() { n = 0; p = &buf; p = 0; } };
struct U : D { V v; __forceinline U() {} };
struct X : D { char pad[0x10]; U u; __forceinline X() {} };
#pragma code_seg()
void sub_140591290(void *x)
{
    new (x) X;
}
