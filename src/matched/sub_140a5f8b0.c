typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
struct sub_140a514f0 { char d[0xa8]; sub_140a514f0(); };
struct Ref { virtual void destroy(); int strong, weak; Ref() : strong(1), weak(1) {} };
struct Block : Ref {
    sub_140a514f0 obj;
    void *operator new(u64 n) { return sub_140175460(n); }
    void operator delete(void *p, u64 n) { sub_140175470(p, n); }
};
struct S { sub_140a514f0 *ptr; Block *owner; S(sub_140a514f0 *p, Block *o) : ptr(p), owner(o) {} S(const S &); ~S(); };
S sub_140a5f8b0() { Block *b = new Block; return S(&b->obj, b); }
