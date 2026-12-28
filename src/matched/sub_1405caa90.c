extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1405caa50 { sub_1405caa50(); ~sub_1405caa50(); char a[8]; };
struct sub_1405caa90 : sub_1405caa50 { unsigned h; void* f; sub_1405caa90(void** a); };
sub_1405caa90::sub_1405caa90(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
