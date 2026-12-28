struct Tag {};
struct E { char c[8]; };
extern void destroy(E *, E *, Tag);
extern void fr(void *);
struct __declspec(code_seg(".x")) V {
    E *data; __int64 size, cap;
    __forceinline ~V() { destroy(data, data + size, Tag()); if (cap >= 0) { fr(data); data = 0; } }
};
struct A { virtual void k(); char pad[0x210]; V v; ~A(); };
A::~A() {}
