extern "C" unsigned sub_140175420(const void*); extern "C" void sub_140225170();
struct sub_1402acf10 { sub_1402acf10(); ~sub_1402acf10(); char a[8]; };
struct sub_1402acf50 : sub_1402acf10 { unsigned h; void* f; sub_1402acf50(void** a); };
sub_1402acf50::sub_1402acf50(void** a){ void* p = (void*)&sub_140225170; unsigned x = sub_140175420(*a); x ^= sub_140175420(p); h = x; f = p; }
