extern "C" void sub_1409adf60(void *);
struct Base { void *vt; Base() { sub_1409adf60(this); } ~Base(); };
struct sub_140920a30 : Base { sub_140920a30(); };
sub_140920a30::sub_140920a30() { (*(void (**)(void *))(*(char **)this + 0x18))(this); }
