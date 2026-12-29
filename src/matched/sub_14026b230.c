typedef void (*F)(void *, const void *, int);
struct Cap {
    void *inv;
    F *mgr;
    char s[0x10];
    __forceinline Cap(const Cap &o) { F f = *o.mgr; f(s, o.s, 1); inv = o.inv; mgr = o.mgr; }
    __forceinline ~Cap() { F f = *mgr; f(s, 0, 0); }
};
struct Item;
void sub_14026b310(Item *, Item *, Cap);
void sub_14026b520(Item *, Item *, Cap);
void sub_14026b230(Item *first, Item *last, Cap fn) {
    sub_14026b310(first, last, fn);
    sub_14026b520(first, last, fn);
}
