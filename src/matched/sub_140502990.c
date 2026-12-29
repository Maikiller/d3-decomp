extern "C" void sub_14017db80(void *);
struct Text {
    void *data;
    __int64 size, capacity;
    ~Text() { sub_14017db80(this); }
};
struct Record {
    ~Record() {}
    void *type;
    Text name;
};
struct Owner {
    void *type;
    struct Resource {
        void (**release)(void *, int, int);
        void *value;
        __int64 size;
        ~Resource() { (*release)(&value, 0, 0); }
    } resource;
    Record record;
    ~Owner();
};
Owner::~Owner() {

}
