extern "C" void sub_140963190(void *);
struct RefCounted {
    virtual void destroy(unsigned);
    int count;
};
struct ResourcePtr {
    RefCounted *p;
    ~ResourcePtr() { if (p && --p->count == 0) p->destroy(1); }
};
struct Callback { void (*invoke)(void *, int, int); };
struct Buffer {
    char storage[0x30];
    ~Buffer() { sub_140963190(this); }
};
struct CallbackState {
    void *header;
    Callback *ops;
    char data[0x10];
    ~CallbackState() { ops->invoke(data, 0, 0); }
};
struct State : CallbackState {
    Buffer buffer;
    RefCounted *resource;
    ~State() {
        RefCounted *r = resource;
        if (r && --r->count == 0)
            r->destroy(1);
    }
};
struct sub_140e01bd0 {
    void *header;
    State state;
    ~sub_140e01bd0();
};
sub_140e01bd0::~sub_140e01bd0() {}
