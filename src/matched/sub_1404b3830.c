extern "C" void sub_14017db80(void *), sub_1404badf0(void *);
struct Owner {
    void *ptr;
    ~Owner() noexcept(false) { if (ptr) sub_1404badf0(ptr); }
};
struct Object {
    void *head;
    Owner owner;
    ~Object() noexcept(false) { sub_14017db80((char *)this + 0x18); }
};
extern "C" void sub_1404b3830(Object *p) { p->~Object(); }
