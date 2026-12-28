#pragma pack(push,4)
void Fa(void*);
struct __declspec(code_seg(".oth")) M { void* p; __forceinline M(void* q):p(q){} __forceinline ~M(){ Fa(this); } };
struct D { virtual void v(); M m; __int64 x10; int x18; int x1c; int x20; __int64 x24; int x2c; __int64 x30; __int64 x38;
  D(void* p, int a, int b); };
D::D(void* p, int a, int b) : m(p), x10(-1), x18(a), x1c(b), x20(0), x24(3), x2c(0), x30(0), x38(0) {}
#pragma pack(pop)
