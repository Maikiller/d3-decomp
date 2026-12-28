extern "C" void sub_140175be0(void *);
struct sub_140ad1da0 { virtual ~sub_140ad1da0(); };
struct Arr { void *p; __int64 n, cap; ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct Obj : sub_140ad1da0 { Arr a; virtual ~Obj(); };
Obj::~Obj() {}
