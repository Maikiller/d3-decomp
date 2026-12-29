struct sub_1401ff7f0 { ~sub_1401ff7f0(); };
struct Member { sub_1401ff7f0 s; ~Member() {} };
struct Obj {
    virtual ~Obj();
    Member member;
};
extern "C" void sub_1409214a0(Obj *);
extern "C" void *g_141125ab8[];

Obj::~Obj() { sub_1409214a0(this); }
