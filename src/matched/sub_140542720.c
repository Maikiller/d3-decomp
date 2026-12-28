extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1405426e0 { sub_1405426e0(); ~sub_1405426e0(); char a[8]; };
struct sub_140542720 : sub_1405426e0 { unsigned h; void* f; sub_140542720(void** a); };
sub_140542720::sub_140542720(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
