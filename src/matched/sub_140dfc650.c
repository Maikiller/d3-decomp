struct sub_14095a2d0 { char d[0x30]; ~sub_14095a2d0(); };
struct sub_1409356b0 { char d[0x10]; ~sub_1409356b0(); };
struct F { void (**ops)(void *, void *, int); char data[0x10]; __forceinline ~F() { ops[0](data, 0, 0); } };
struct sub_140dfc650 { void *x; F f; sub_14095a2d0 a; sub_1409356b0 b; ~sub_140dfc650(); };
sub_140dfc650::~sub_140dfc650() {}
