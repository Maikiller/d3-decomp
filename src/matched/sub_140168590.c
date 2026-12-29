extern "C" void sub_14016aae0(void *);
struct Interface { virtual void a() = 0; virtual void b() = 0; virtual void release() = 0; };
struct Ptr { Interface *p; ~Ptr() { if (p) p->release(); } };
struct Holder { char d[0x18]; Ptr ptr; ~Holder() { sub_14016aae0(this); } };
struct sub_140168590 { char pad[0x18]; Holder holder; ~sub_140168590(); };
sub_140168590::~sub_140168590() {}
