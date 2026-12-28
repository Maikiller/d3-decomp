extern "C" void sub_1404badf0(void *);
struct Owner {
    void *ptr;
    ~Owner() noexcept(false) {
        if (ptr)
            sub_1404badf0(ptr);
    }
};
struct Object {
    char data[0x18];
    Owner owner;
    virtual ~Object() noexcept(false) {}
};

extern "C" void sub_1409f26f0(Object *p) {
    p->Object::~Object();
}
