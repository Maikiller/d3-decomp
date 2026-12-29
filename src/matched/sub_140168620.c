struct Object { virtual void a(); virtual void b(); virtual void release(); };
struct Handle { Object *object; ~Handle() { if (object) object->release(); } };
struct sub_140168620 { void *d; Handle h; ~sub_140168620(); };
sub_140168620::~sub_140168620() {}
