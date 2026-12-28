typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X void sub_140175be0(void*);
void operator delete(void*, size_t);
struct __declspec(code_seg("hlp")) V{ void* p; u64 n; i64 cap; __forceinline ~V(){ if(cap>=0){ sub_140175be0(p); p=0; } } };
struct A{ V v; u64 pad;
  __declspec(code_seg("hlp")) A();
  __declspec(code_seg("hlp")) __forceinline virtual ~A(){} };
A::A(){}
