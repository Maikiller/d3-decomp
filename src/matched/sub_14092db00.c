typedef unsigned __int64 size_t;
void operator delete(void*, size_t);
struct B { virtual ~B(){} };
struct X : B { virtual __forceinline ~X(){} };
#pragma code_seg(".text$zz")
X* mk(){ return new X; }
