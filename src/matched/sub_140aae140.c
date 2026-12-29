extern "C" void sub_1404badf0(void *);
struct I { void *ptr; ~I() noexcept(false) { if (ptr) sub_1404badf0(ptr); } };
struct Holder { void *owner; I i; };
struct Obj { char prefix[0x10]; Holder holder; };
extern "C" void sub_140aae140(Obj *p) { p->holder.~Holder(); }
