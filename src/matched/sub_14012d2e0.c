struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct B : D { virtual void v(); char k; __forceinline B(){k=0;} }; struct T : B { virtual void v(); int c; void*d; __forceinline T(int c,void*d):c(c),d(d){} };
#pragma code_seg()
void*f(void*t,int c,void*d){ return new(t) T(c,d); } /* sub_14012d2e0 */
