typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
void* operator new(size_t, void*);
X void sub_1401bc010(void*); X void sub_14017db80(void*); X void sub_140174030(void*,void*);
struct __declspec(code_seg("hlp")) B{ char d[0x18]; ~B() noexcept(false); };
struct __declspec(code_seg("hlp")) C{ char d[0x8]; ~C() noexcept(false); };
struct __declspec(code_seg("hlp")) T{ char pad[0x10]; B a; B b; B c; B d; B e; char gap[8]; C f; __forceinline ~T() noexcept {} };
struct __declspec(code_seg("hlp")) Node{ u64 link; T t; __forceinline ~Node() noexcept {} };
struct L{ char pad[0x10]; int count; void* pool; };
X void sub_1401be770(L* l, Node* n){
  l->count--; void* p=l->pool;
  n->~Node();
  sub_140174030(p,n);
}
