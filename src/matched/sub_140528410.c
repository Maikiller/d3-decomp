extern "C" void sub_14017db80(void *);

struct String {
    void *data;
    __int64 size, capacity;
    ~String() noexcept(false) { sub_14017db80(this); }
};
struct Fields {
    void *type;
    String a, b, c;
    __forceinline ~Fields() noexcept(false) {}
};
struct sub_140528410 {
    void *header;
    Fields fields;
    ~sub_140528410() noexcept(false);
};
sub_140528410::~sub_140528410() noexcept(false) {}
