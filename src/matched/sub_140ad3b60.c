extern "C" char g_141162ae0[];
struct Base { void sub_140b19c60(); ~Base() { sub_140b19c60(); } };
struct Member : Base {
    void *volatile table;
    void *context;
    ~Member() { table = g_141162ae0; }
};
struct Last { void sub_140b19c70(); ~Last() { sub_140b19c70(); } };
struct Object {
    char prefix[0x18];
    Member member;
    Last last;
};
extern "C" void sub_140ad3b60(Object *p) { p->~Object(); }
