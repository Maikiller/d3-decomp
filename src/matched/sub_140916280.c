extern void *vt_141125050[];
struct Base { ~Base(); };
struct Inner : Base { char data[0x20]; ~Inner() {} };
struct Member { ~Member(); };
struct sub_140916280 { void **vt; Inner inner; Member member; ~sub_140916280(); };
sub_140916280::~sub_140916280() { vt = vt_141125050; }
