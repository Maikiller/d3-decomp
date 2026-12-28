struct sub_14017db80 { char d[8]; ~sub_14017db80(); };
struct sub_14020b7b0 { char header[0x20]; ~sub_14020b7b0(); };
struct Part { char data[0x28]; sub_14017db80 inner; };
struct Base { sub_14020b7b0 x; };
struct Layer { Base b; };
struct Owner { Layer layer; Part part; ~Owner(); };
Owner::~Owner() {}
void sub_14020f840(Owner *p) { p->~Owner(); }
