struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct T : D { virtual void v(); __forceinline T(){} };
#pragma code_seg()
void f(void*t){ new(t) T; } /* sub_140591630 */
