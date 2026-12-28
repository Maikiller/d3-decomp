extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14012c270(T*, void*); ~T() { sub_14012c270(this, *(void**)(head + 8)); sub_140175470(head, 0x70); } };
struct sub_14012e810 { T t; ~sub_14012e810(); };
sub_14012e810::~sub_14012e810() {}
