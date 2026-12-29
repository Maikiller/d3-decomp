extern "C" void *sub_140175460(unsigned __int64);
struct sub_140ed4000 { char d[0x20]; sub_140ed4000(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140ed4000 *p; H(sub_140ed4000 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140e1bf80() { return H(new sub_140ed4000); }
