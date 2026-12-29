extern "C" void *sub_140175460(unsigned __int64);
struct sub_140909b20 { char d[0x90]; sub_140909b20(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140909b20 *p; H(sub_140909b20 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_14090a810() { return H(new sub_140909b20); }
