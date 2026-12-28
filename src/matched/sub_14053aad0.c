typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
extern "C" void sub_140175be0(void *p);
void sub_140175470(void *p, u64 n);
void sub_14053aaa0(void *p);
void sub_14053abc0(void *p);
void sub_140851d10(void *p);
void sub_140851dc0(void *p);
void sub_140851f60(void *p);
struct __declspec(code_seg(".text$zz")) A { char x[0x30]; __forceinline ~A() { sub_140851f60(this); } };
struct __declspec(code_seg(".text$zz")) B { char x[0x28]; __forceinline ~B() { sub_140851dc0(this); } };
struct __declspec(code_seg(".text$zz")) C { char x[0x668]; __forceinline ~C() { sub_140851d10(this); } };
struct __declspec(code_seg(".text$zz")) P { char x[0x28]; __forceinline ~P() { sub_14053aaa0(this); } __forceinline void operator delete(void *p, size_t n) { sub_140175470(p, n); } };
struct __declspec(code_seg(".text$zz")) R { void *p; i64 n; i64 cap; __forceinline ~R() { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct __declspec(code_seg(".text$zz")) U { P *ptr; __forceinline ~U() { if (ptr) delete ptr; } };
struct __declspec(code_seg(".text$zz")) O {
    R r1; R r2; R r3; char p[0x10]; A a; B b; C c; U u;
    virtual __declspec(code_seg(".text$mn")) ~O();
};
__declspec(code_seg(".text$mn")) O::~O()
{
    sub_14053abc0(this);
}
