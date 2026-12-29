extern "C" void sub_14017db80(void *);
struct Text {
    char data[0x18];
    ~Text() noexcept(false) { sub_14017db80(this); }
};
struct Inner {
    char data[0x28];
    Text text;
};
struct Member {
    void *header;
    Inner inner;
};
struct Object {
    Text first;
    Member second;
};
extern "C" void sub_1401ba730(Object *obj) { obj->~Object(); }
