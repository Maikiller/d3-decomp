extern void sub_14010ef00(void *);
struct Item {
    void *vtable, *ptr;
    ~Item();
};
Item::~Item() {
    if (ptr) sub_14010ef00(ptr);
}
