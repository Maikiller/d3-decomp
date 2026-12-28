extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_140163860(T*, void*); ~T() { sub_140163860(this, *(void**)(head + 8)); sub_140175470(head, 0x60); } };
struct sub_1401652b0 { T t; ~sub_1401652b0(); };
sub_1401652b0::~sub_1401652b0() {}
