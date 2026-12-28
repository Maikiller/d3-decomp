struct sub_140ee4c50 { char d[0x30]; ~sub_140ee4c50(); };
struct sub_14095a2d0 { char d[0x10]; ~sub_14095a2d0(); };
struct F { void (**ops)(void *, void *, int); char data[0x10]; __forceinline ~F() { ops[0](data, 0, 0); } };
struct sub_140e02420 { void *x; F f; sub_140ee4c50 a; sub_14095a2d0 b; ~sub_140e02420(); };
sub_140e02420::~sub_140e02420() {}
