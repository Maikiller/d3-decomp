struct Item { virtual void reset(); virtual void release(); };
extern "C" void *sub_140b79000(void *, void *);
extern "C" void sub_140b77ce0(void *);
extern "C" bool sub_140b77d70(void *);
extern "C" void sub_140b79180(void *, Item *);
struct Guard {
    Item *item;
    void *owner;
    __forceinline Guard(Item *p, void *v) : item(p), owner(v) {
        if (p) sub_140b77ce0((char *)p + 0x8);
    }
    Guard(const Guard &);
    Guard(Guard &&);
    __forceinline ~Guard() {
        sub_140b79180(owner, item);
        if (item && sub_140b77d70((char *)item + 0x8)) item->release();
    }
};
__forceinline Guard acquire(Item *p) {
    Guard guard(p, sub_140b79000((char *)p + 0x38, p));
    return guard;
}
__forceinline Guard getLock(Item *p) {
    Guard g = acquire(p);
    return g;
}
__forceinline Guard lockItem(Item *p) {
    Guard g = getLock(p);
    return g;
}
extern "C" unsigned char sub_140b791b0(void *, void *, int);
extern "C" void sub_140bd8550(Item *, char *, unsigned char);
void sub_140bd8630(char *p, void *a, void *b) {
    *(void **)(p + 0x18) = 0;
    unsigned char result = sub_140b791b0(a, b, 0);
    Item *item = *(Item **)p;
    Guard lock = lockItem(item);
    item = lock.item;
    sub_140bd8550(item, p, result);
}
