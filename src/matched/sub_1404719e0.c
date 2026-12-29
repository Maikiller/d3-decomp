typedef __int64 i64;
extern "C" void sub_14017db80(void *), sub_1401ff980(void *), sub_140175be0(void *);
struct V { void *p; i64 n; i64 cap; ~V() { if (cap >= 0) sub_140175be0(p); } };
struct X { char d[8]; ~X() { sub_14017db80(this); } };
struct B { char d[0x2d8]; ~B() { sub_1401ff980(this); } };
struct Y : B { X x; char rest[0x10]; };
struct T { char pad[0x18]; V v; char pad2[0x20]; Y y; };
struct U { char d[0x348]; };
extern "C" void sub_1404719e0(T *f, T *l) { for (; f != l; f = (T *)((char *)f + 0x348)) f->~T(); }
