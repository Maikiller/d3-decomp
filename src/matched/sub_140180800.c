void operator delete(void *, unsigned __int64);
struct __declspec(code_seg(".x")) B { virtual __forceinline ~B() {} };
struct A : B { A(); virtual ~A(); };
__declspec(code_seg(".x")) __forceinline A::~A() {}
__declspec(code_seg(".x")) A::A() {}
