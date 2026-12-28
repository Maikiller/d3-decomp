void Dm(void*); void Z(void*, unsigned __int64);
struct __declspec(code_seg(".oth")) Inner { char c; __forceinline ~Inner(){ Dm(this); } };
struct __declspec(code_seg(".oth")) M { char pad[0x60]; Inner in; __forceinline ~M(){} };
struct __declspec(code_seg(".oth")) Base { virtual void v(); __forceinline ~Base(){} };
struct __declspec(code_seg(".oth")) __declspec(novtable) D : Base { void* x8; M m; __forceinline ~D(){} };
void* f(D* p, unsigned int fl){ p->~D(); if (fl & 1) Z(p, 0x3378); return p; }
