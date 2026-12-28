extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_14054d3d0 { sub_14054d3d0(); ~sub_14054d3d0(); char a[8]; };
struct sub_14054d410 : sub_14054d3d0 { unsigned h; void* f; sub_14054d410(void** a); };
sub_14054d410::sub_14054d410(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
