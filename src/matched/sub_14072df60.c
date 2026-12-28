struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct T : D { void *a, *b; __forceinline T() { b = 0; a = 0; } };
#pragma code_seg()
void sub_14072df60(void *t)
{
    new (t) T;
}
