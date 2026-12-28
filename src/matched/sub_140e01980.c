struct Ref {
    virtual void *release(int);
    int count;
};
struct sub_140f17e20 { char data[0x28]; ~sub_140f17e20(); };
struct Callback {
    void *head;
    void (**table)(void *, int, int);
    char data[0x10];
    ~Callback() { table[0](data, 0, 0); }
};
struct State {
    Callback cb;
    sub_140f17e20 member;
    Ref *ref;
    ~State() {
        Ref *obj = ref;
        if (obj && --obj->count == 0)
            obj->release(1);
    }
};
struct Object { void *owner; State state; };
extern "C" void sub_140e01980(Object *p) { p->~Object(); }
