extern "C" void *sub_140175460(unsigned __int64);
struct sub_140903640 { char d[0x78]; sub_140903640(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140903640 *p; H(sub_140903640 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140903380() { return H(new sub_140903640); }
