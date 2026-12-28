struct sub_1401ff980 { ~sub_1401ff980(); };
struct sub_14017db80 { ~sub_14017db80(); };
struct Item : sub_1401ff980 {
    char data[0x2d8];
    sub_14017db80 tail;
    ~Item() {}
};

extern "C" void sub_140209b50(Item *first, Item *last) {
    for (; first != last; first = (Item *)((char *)first + 0x2f8))
        first->~Item();
}
