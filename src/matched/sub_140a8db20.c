struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct B : D { virtual void v(); __forceinline B(){} }; struct T : B { virtual void v(); __forceinline T(){} };
#pragma code_seg()
void*f(void*t){ return new(t) T; } /* sub_140a8db20 */
