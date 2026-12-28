extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140551f80 { sub_140551f80(); ~sub_140551f80(); char a[8]; };
struct sub_140551fc0 : sub_140551f80 { unsigned h; void* f; sub_140551fc0(void** a); };
sub_140551fc0::sub_140551fc0(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
