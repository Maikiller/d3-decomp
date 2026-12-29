extern "C" void *sub_140175460(unsigned __int64);
struct sub_140916160 { char data[0xd8]; sub_140916160(void *); void *operator new(size_t n) { return sub_140175460(n); } void operator delete(void *); };
struct Ptr { sub_140916160 *v; Ptr(sub_140916160 *p) : v(p) {} ~Ptr(); }; Ptr sub_140917db0(void **src) { return Ptr(new sub_140916160(*src)); }
