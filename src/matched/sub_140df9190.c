struct Mgr { void (*f)(void *, void *, int); };
struct F { Mgr *m; char buf[0x8]; ~F() { void (*fn)(void *, void *, int) = m->f; fn(buf, 0, 0); } };
struct sub_1409353b0 { char d[0x28]; ~sub_1409353b0(); };
struct sub_140df9190 { char h[0x8]; sub_1409353b0 a; F f; ~sub_140df9190(); };
sub_140df9190::~sub_140df9190() {}
