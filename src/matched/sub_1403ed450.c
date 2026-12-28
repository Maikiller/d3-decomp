typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
struct sub_1403ed8c0 { char c[0x18]; sub_1403ed8c0(); void *operator new(u64 n) { return sub_140175460(n); } void operator delete(void *p, u64 n) { sub_140175470(p, n); } };
struct S { sub_1403ed8c0 *p; S(sub_1403ed8c0 *q) : p(q) {} S(const S &); ~S(); };
S sub_1403ed450() { return S(new sub_1403ed8c0); }
