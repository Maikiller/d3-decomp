typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_140175be0(void*);
#pragma code_seg(".aux")
struct T { void *p; u64 q; u64 cap; u64 r[2]; __forceinline ~T() { if (!(cap & 0x8000000000000000ULL)) sub_140175be0(p); } };
#pragma code_seg()
struct O { virtual void v0(); virtual void v1(); virtual void v2(void*); };
struct C { char p[0x60]; O *o; T get(); void f(); };
void C::f() { O *x = o; void (*fn)(O*, void*) = (void(*)(O*,void*))((*(void***)x)[2]); fn(x, get().p); }
