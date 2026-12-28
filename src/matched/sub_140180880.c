void operator delete(void *, unsigned __int64);
struct A { A(); virtual ~A(); };
__declspec(code_seg(".x")) __forceinline A::~A() {}
__declspec(code_seg(".x")) A::A() {}
