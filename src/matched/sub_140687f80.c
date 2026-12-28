extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140687f40 { sub_140687f40(); ~sub_140687f40(); char a[8]; };
struct sub_140687f80 : sub_140687f40 { unsigned h; void* f; sub_140687f80(void** a); };
sub_140687f80::sub_140687f80(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
