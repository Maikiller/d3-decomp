extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_140119b70(T*, void*); ~T() { sub_140119b70(this, *(void**)(head + 8)); sub_140175470(head, 0x48); } };
struct sub_14012e840 { T t; ~sub_14012e840(); };
sub_14012e840::~sub_14012e840() {}
