extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14012c090(T*, void*); ~T() { sub_14012c090(this, *(void**)(head + 8)); sub_140175470(head, 0x88); } };
struct sub_14012e780 { T t; ~sub_14012e780(); };
sub_14012e780::~sub_14012e780() {}
