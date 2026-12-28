struct sub_14017db80 { ~sub_14017db80(); };
struct Wrap { sub_14017db80 field; };
struct Inner { char prefix[0x10]; Wrap field; };
struct Mid;
struct Member { Inner inner; };
struct Object { char prefix[0x8]; Member member; ~Object(); };
Object::~Object() {}
void sub_140653390(Object *p) { p->~Object(); }
