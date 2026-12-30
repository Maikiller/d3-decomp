extern "C" char g_14115cd00[], g_14115cd30[];
extern "C" void sub_140c158e0(void *);
struct Member {
    Member(int) { sub_140c158e0(this); }
    ~Member();
    void *data;
};
struct Base {
    void *table;
    Base() : table(g_14115cd00) {}
    void derive() { table = g_14115cd30; }
    ~Base();
};
struct Object : Base {
    Member member;
    void *next;
    Object();
};
Object::Object() : Base(), member((derive(), 0)), next(0) {}
