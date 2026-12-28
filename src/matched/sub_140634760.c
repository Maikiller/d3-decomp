extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_140634720 { sub_140634720(); ~sub_140634720(); char a[8]; };
struct sub_140634760 : sub_140634720 { unsigned h; void* f; sub_140634760(void** a); };
sub_140634760::sub_140634760(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
