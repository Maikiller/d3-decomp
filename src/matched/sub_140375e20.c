typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
struct sub_14057baf0 { char c[0x20]; sub_14057baf0(void *); void *operator new(u64 n) { return sub_140175460(n); } void operator delete(void *p, u64 n) { sub_140175470(p, n); } };
struct S { sub_14057baf0 *p; S(sub_14057baf0 *q) : p(q) {} S(const S &); ~S(); };
S sub_140375e20(void *a) { return S(new sub_14057baf0(a)); }
