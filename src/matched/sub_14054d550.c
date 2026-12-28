extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_14054d510 { sub_14054d510(); ~sub_14054d510(); char a[8]; };
struct sub_14054d550 : sub_14054d510 { unsigned h; void* f; sub_14054d550(void** a); };
sub_14054d550::sub_14054d550(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
