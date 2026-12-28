extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1406c0a00 { sub_1406c0a00(); ~sub_1406c0a00(); char a[8]; };
struct sub_1406c0a40 : sub_1406c0a00 { unsigned h; void* f; sub_1406c0a40(void** a); };
sub_1406c0a40::sub_1406c0a40(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
