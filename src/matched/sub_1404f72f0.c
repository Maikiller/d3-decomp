struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct T : D { char pad0[0x18]; void *a; void *b; __forceinline T() { b = 0; a = 0; } };
#pragma code_seg()
void sub_1404f72f0(void *t)
{
    new (t) T;
}
