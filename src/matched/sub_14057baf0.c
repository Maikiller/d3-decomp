struct __declspec(code_seg(".oth")) I1 { __forceinline I1(){} __forceinline ~I1(){} virtual void a(); };
struct __declspec(code_seg(".oth")) I2 { __forceinline I2(){} __forceinline ~I2(){} virtual void b(); };
struct D : I1, I2 { void* x; bool y; D(void* p); virtual void a(); virtual void b(); };
D::D(void* p) : x(p), y(false) {}
