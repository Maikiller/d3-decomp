extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140542640 { sub_140542640(); ~sub_140542640(); char a[8]; };
struct sub_140542680 : sub_140542640 { unsigned h; void* f; sub_140542680(void** a); };
sub_140542680::sub_140542680(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
