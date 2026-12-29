extern "C" void *sub_140175460(unsigned __int64);
struct sub_140ac0240 { char d[0x38]; sub_140ac0240(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct H { sub_140ac0240 *p; H(sub_140ac0240 *q) : p(q) {} H(const H &); H(H &&o); ~H(); };
H sub_140aa4b40() { return H(new sub_140ac0240); }
