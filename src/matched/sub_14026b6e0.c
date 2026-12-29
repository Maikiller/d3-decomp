typedef void (*F)(void *, const void *, int);
struct Cap {
    void *inv;
    F *mgr;
    char s[0x10];
    __forceinline Cap(const Cap &o) { F f = *o.mgr; f(s, o.s, 1); inv = o.inv; mgr = o.mgr; }
    __forceinline ~Cap() { F f = *mgr; f(s, 0, 0); }
};
struct Item { char d[0x238]; };
void sub_140269cd0(Item *, Item *, __int64, Cap);
void sub_14026b6e0(Item *first, Item *last, Cap fn) {
    sub_140269cd0(first, last, last - first, fn);
}
