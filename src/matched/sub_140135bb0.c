struct Item {
    Item(void*, void*);
    ~Item();
};
struct Source {
    Item sub_140135bb0();
};
Item Source::sub_140135bb0() {
    return Item((char*)this+0x48, (char*)this+0x28);
}
