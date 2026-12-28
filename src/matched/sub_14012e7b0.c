extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14012c140(T*, void*); ~T() { sub_14012c140(this, *(void**)(head + 8)); sub_140175470(head, 0xc8); } };
struct sub_14012e7b0 { T t; ~sub_14012e7b0(); };
sub_14012e7b0::~sub_14012e7b0() {}
