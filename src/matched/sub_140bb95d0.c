struct sub_140b78120 { char data[0x18]; ~sub_140b78120(); };
struct Owner { sub_140b78120 a; sub_140b78120 b; sub_140b78120 c; ~Owner(); };
Owner::~Owner() {}
void sub_140bb95d0(Owner *p) { p->~Owner(); }
