extern char data[];
extern void sub_140147a20(void *);
extern void sub_140175be0(void *);
extern void sub_1401203f0(void *);
extern void sub_1401209c0(void *);
struct Item {
    void *fields[16];
    ~Item();
};
Item::~Item() {
    void **a = (void **)this;
    sub_140147a20(*a);
    sub_140175be0(*a);
    sub_1401203f0(a + 1);
    sub_1401209c0(data);
}
