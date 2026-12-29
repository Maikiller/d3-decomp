extern "C" void *sub_140175460(unsigned __int64);
struct sub_140ebe2e0 { char data[0x130]; sub_140ebe2e0(void *); void *operator new(size_t n) { return sub_140175460(n); } void operator delete(void *); };
struct Ptr { sub_140ebe2e0 *v; Ptr(sub_140ebe2e0 *p) : v(p) {} ~Ptr(); }; Ptr sub_140de1610(void **src) { return Ptr(new sub_140ebe2e0(*src)); }
