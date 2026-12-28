extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14012c010(T*, void*); ~T() { sub_14012c010(this, *(void**)(head + 8)); sub_140175470(head, 0x50); } };
struct sub_14012e750 { T t; ~sub_14012e750(); };
sub_14012e750::~sub_14012e750() {}
