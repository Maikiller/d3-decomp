extern "C" void *sub_140175460(unsigned __int64);
struct sub_1409bcc60 { char d[0x40]; sub_1409bcc60(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_1409bcc60 *p; H(sub_1409bcc60 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_14090f2f0() { return H(new sub_1409bcc60); }
