extern void sub_140147a20(void *);
extern void sub_140175be0(void *);
extern void sub_140149f50(void *);
struct Item {
    void *fields[16];
    ~Item();
};
Item::~Item() {
    void **a = (void **)this;
        sub_140147a20(a[14]);
        sub_140175be0(a[14]);
        a[14] = 0;
    }
    sub_140149f50(a + 1);
}
