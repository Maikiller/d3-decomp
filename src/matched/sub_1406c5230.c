extern "C" void *sub_140175460(unsigned __int64);
struct sub_140907a30 { char d[0x58]; sub_140907a30(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140907a30 *p; H(sub_140907a30 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_1406c5230() { return H(new sub_140907a30); }
