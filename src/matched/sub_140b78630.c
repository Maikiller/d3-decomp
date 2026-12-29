extern "C" void sub_140b78120(void *);
struct Item {
    char d0[0x8];
    struct M {
        char d[0x18];
        ~M() { sub_140b78120(this); }
    } m;
    ~Item() {}
};
struct Tab {
    int *slots;
    Item *items;
    char d[0x10];
    unsigned nslots;
    unsigned count;
};
void sub_140b78630(Tab *t)
{
    if (t->slots) {
        for (unsigned i = 0; i < t->nslots; ++i)
            t->slots[i] = -1;
    }
    for (unsigned i = 0; i < t->count; ++i)
        t->items[i].~Item();
    t->count = 0;
}
