extern unsigned char sub_140112480(void *);
extern void sub_140113400(void *), sub_140111f40(void *);
struct Item {
    void *fields[16];
    ~Item();
};
Item::~Item() {
    void **a = (void **)this;
        sub_140113400(a[3]);
        sub_140111f40(a[3]);
    }
}
