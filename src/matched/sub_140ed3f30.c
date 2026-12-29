extern "C" void *sub_140175460(unsigned __int64);
struct sub_140ed3fc0 { char d[0x80]; sub_140ed3fc0(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140ed3fc0 *p; H(sub_140ed3fc0 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140ed3f30() { return H(new sub_140ed3fc0); }
