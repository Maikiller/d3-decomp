#pragma code_seg(".x")
struct B { virtual void v(); ~B(); }; struct T : B { virtual void v(); __forceinline ~T(){} };
#pragma code_seg()
void f(T*t){ t->~T(); } /* sub_14058a830 */
