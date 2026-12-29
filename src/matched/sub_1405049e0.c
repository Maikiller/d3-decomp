struct sub_14017db80 { char d[0x18]; ~sub_14017db80(); };
struct Inner { void *owner; sub_14017db80 text; };
struct Closure { void (**release)(void *, int, int); char data[0x10]; ~Closure() noexcept(false) { (*release)(data, 0, 0); } }; struct sub_1405049e0 { void *head; Closure cb; Inner inner; ~sub_1405049e0(); };
sub_1405049e0::~sub_1405049e0() {}
