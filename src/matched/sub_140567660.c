struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct T : D { char pad0[0x18]; void *a; char pad1[16]; void *b; __forceinline T() { b = 0; a = 0; } };
#pragma code_seg()
void sub_140567660(void *t)
{
    new (t) T;
}
