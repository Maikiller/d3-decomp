extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140223270 { sub_140223270(); ~sub_140223270(); char a[8]; };
struct sub_1402232b0 : sub_140223270 { unsigned h; void* f; sub_1402232b0(void** a); };
sub_1402232b0::sub_1402232b0(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
