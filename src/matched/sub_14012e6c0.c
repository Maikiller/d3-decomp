extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14012bf30(T*, void*); ~T() { sub_14012bf30(this, *(void**)(head + 8)); sub_140175470(head, 0x140); } };
struct sub_14012e6c0 { T t; ~sub_14012e6c0(); };
sub_14012e6c0::~sub_14012e6c0() {}
