extern "C" void sub_1404badf0(void *);
struct Callback {
    void *table;
    char data[0x18];
    ~Callback() { (*(void (**)(void *, int, int))table)(data, 0, 0); }
};
struct Object {
    void *head;
    Callback callback;
    void *ptr;
    ~Object() { if (ptr) sub_1404badf0(ptr); }
};
void sub_140910200(Object *p) { p->~Object(); }
