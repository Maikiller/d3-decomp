struct sub_14017db80 { char data[0x18]; ~sub_14017db80(); };
struct Owner { sub_14017db80 a; sub_14017db80 b; sub_14017db80 c; ~Owner(); };
Owner::~Owner() {}
void sub_14028a8a0(Owner *p) { p->~Owner(); }
