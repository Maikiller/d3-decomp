extern "C" void sub_1402a2650(void *, const void *);
extern "C" void sub_14017da80(void *, const void *);
extern "C" void sub_1407f7f30(void *, const void *);
struct __declspec(align(8)) Stream {
    char data[0x2d0];
    Stream(const Stream &o) { sub_1402a2650(this, &o); }
    ~Stream();
};
struct Text {
    char data[0x18];
    Text(const Text &o) { sub_14017da80(this, &o); }
    ~Text();
};
struct Item {
    char data[0x30];
    Item(const Item &o) { sub_1407f7f30(this, &o); }
    ~Item();
};
struct Tail {
    Stream stream;
    int value;
    Tail(const Tail &o) : stream(o.stream), value(o.value) {}
    ~Tail();
};
struct sub_140479fe0 {
    int id;
    Stream stream;
    Text text;
    int a, b;
    Item item;
    void *c, *d;
    Tail tail;
    sub_140479fe0(const sub_140479fe0 &);
};
sub_140479fe0::sub_140479fe0(const sub_140479fe0 &o)
    : id(o.id), stream(o.stream), text(o.text), a(o.a), b(o.b),
      item(o.item), c(o.c), d(o.d), tail(o.tail) {}
