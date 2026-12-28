struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct B : D { virtual void v(); __forceinline B(){} }; struct T : B { virtual void v(); void*a,*b,*c,*d; __forceinline T(void*a,void*b,void*c,void*d):a(a),b(b),c(c),d(d){} };
#pragma code_seg()
void*f(void*t,void*a,void*b,void*c,void*d){ return new(t) T(a,b,c,d); } /* sub_140b7fcd0 */
