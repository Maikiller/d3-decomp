extern "C" void sub_140175470(void*, unsigned __int64) throw();
struct T { char* head; void sub_14083e690(T*, void*); ~T() { sub_14083e690(this, *(void**)(head + 8)); sub_140175470(head, 0xb0); } };
struct sub_14083e780 { T t; ~sub_14083e780(); };
sub_14083e780::~sub_14083e780() {}
