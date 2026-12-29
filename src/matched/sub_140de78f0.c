extern "C" void *sub_140175460(unsigned __int64);
struct sub_140eccff0 { char d[0x40]; sub_140eccff0(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140eccff0 *p; H(sub_140eccff0 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140de78f0() { return H(new sub_140eccff0); }
