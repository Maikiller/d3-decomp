extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1405c6d40 { sub_1405c6d40(); ~sub_1405c6d40(); char a[8]; };
struct sub_1405c6d80 : sub_1405c6d40 { unsigned h; void* f; sub_1405c6d80(void** a); };
sub_1405c6d80::sub_1405c6d80(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
