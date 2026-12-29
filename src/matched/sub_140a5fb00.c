extern "C" void *sub_140175460(size_t);
extern "C" void *g_14115abc8[];
struct sub_140a60410 {
    __int64 data[4];
    sub_140a60410(void *);
    ~sub_140a60410();
};
struct sub_140aa0a50 { __int64 value; sub_140aa0a50(); };
struct Value : sub_140a60410 {
    void *first, *second;
    sub_140aa0a50 member;
    int state;
    Value(void *src) : sub_140a60410(src), first(0), second(0), state(0) {}
};
struct Header {
    void **table;
    int count, weak;
    Header() : count(1), weak(1) {}
};
struct Ref : Header { Ref() { table = g_14115abc8; } };
struct Control : Ref {
    Value value;
    static void *operator new(size_t size) noexcept { return sub_140175460(size); }
    Control(void *src) : value(src) {}
};
struct Result {
    Value *ptr;
    Control *owner;
    Result(void *src) {
        Control *c = new Control(src);
        ptr = &c->value;
        owner = c;
    }
    ~Result();
};
extern "C" Result sub_140a5fb00(void *src) { return Result(src); }
