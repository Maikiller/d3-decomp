extern "C" void *sub_140175460(unsigned __int64);
struct sub_140ec12c0 { char d[0x2e0]; sub_140ec12c0(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140ec12c0 *p; H(sub_140ec12c0 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140de4240() { return H(new sub_140ec12c0); }
