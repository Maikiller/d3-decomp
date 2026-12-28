extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140551ee0 { sub_140551ee0(); ~sub_140551ee0(); char a[8]; };
struct sub_140551f20 : sub_140551ee0 { unsigned h; void* f; sub_140551f20(void** a); };
sub_140551f20::sub_140551f20(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
