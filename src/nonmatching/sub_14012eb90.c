extern void sub_1401204b0(void *), sub_140157630(void *);
struct Item {
    void *fields[16];
    ~Item();
};
Item::~Item() {
    void **a = (void **)this;
        sub_1401204b0(*a);
        *((char *)a + 8) = 0;
        sub_140157630(*a);
    }
}
