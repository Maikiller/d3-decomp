extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1402acab0 { sub_1402acab0(); ~sub_1402acab0(); char a[8]; };
struct sub_1402acaf0 : sub_1402acab0 { unsigned h; void* f; sub_1402acaf0(void** a); };
sub_1402acaf0::sub_1402acaf0(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
