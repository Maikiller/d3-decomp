extern "C" void sub_1402dfd30(void *);
extern "C" void sub_14017fa50(void *, int);
struct sub_140172f30 { char d[8]; ~sub_140172f30(); };
struct sub_140173530 { char d[8]; ~sub_140173530(); };
struct Ptr { void *p; __forceinline ~Ptr() { p = 0; } };
struct Head { Ptr ptr; char pad[0x10 - 0x8]; };
struct Inner : Head { sub_140172f30 s; __forceinline ~Inner() { sub_14017fa50(this, 0); } };
struct Member { Inner i; };
struct Impl { char h[0x10]; Member m; char g[0x48 - 0x28]; sub_140173530 last; __forceinline ~Impl() { sub_1402dfd30(this); } };
struct Owner { Impl impl; ~Owner(); };
Owner::~Owner() {}
void sub_1402df880(Owner *p) { p->~Owner(); }
