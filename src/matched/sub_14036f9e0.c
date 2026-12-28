extern "C" int sub_140120230(void*); extern "C" void sub_140175470(void*);
struct N { void* a; void (*fn)(void*); };
struct H { char p[0x18]; N* n; ~H() { if (n) { if (!sub_140120230((char*)n + 0x10)) { N* q = n; q->fn((char*)q + 0x18); sub_140175470(q); } n = 0; } } };
struct M : H { ~M() {} };
struct sub_14036f9e0 { char p[0x30]; M m; ~sub_14036f9e0(); };
sub_14036f9e0::~sub_14036f9e0() {}
