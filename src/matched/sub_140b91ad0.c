extern "C" char g_141172600[], g_1411701b8[];
struct Base {
    void *volatile table;
    ~Base() { table = g_1411701b8; }
};
struct Member { void sub_140b780c0(); ~Member() { sub_140b780c0(); } };
struct Object : Base {
    char fields[0x98];
    Member member;
    ~Object();
};
Object::~Object() { table = g_141172600; }
