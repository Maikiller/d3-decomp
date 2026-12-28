extern "C" void sub_140175be0(void*) throw();
struct M { void* p; void* q; __int64 cap; ~M() { if (cap >= 0) sub_140175be0(p); } };
struct sub_140225180 { M m; ~sub_140225180(); };
sub_140225180::~sub_140225180() {}
