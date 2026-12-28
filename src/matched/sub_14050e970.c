#define X __declspec(code_seg(".x"))
struct X A { virtual ~A(); };
struct X B : A { __forceinline virtual ~B() {} };
struct X C : B { __forceinline virtual ~C() {} };
struct X D : C { __declspec(code_seg(".text$mn")) virtual ~D(); };
D::~D() {}
