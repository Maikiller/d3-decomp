typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
struct sub_140950060 {
    char b[0x30];
    sub_140950060();
    void sub_140950a60(const void *);
    void *operator new(u64) { return sub_140175460(0x30); }
    void operator delete(void *);
};
struct sub_140930890 {
    char b[0x60];
    sub_140930890();
    void *operator new(u64) { return sub_140175460(0x60); }
    void operator delete(void *);
};
struct sub_14094ffb0 {
    char b[0x30];
    sub_14094ffb0();
    ~sub_14094ffb0();
};
sub_14094ffb0 sub_1408ff180(const void *a, void *v) {
    sub_14094ffb0 r;
    char *m = (char *)&r;
    U(m,0x10) |= 0x1;
    sub_140950060 *x = *(sub_140950060 **)(m+0x18);
    if (!x) { x = new sub_140950060; *(sub_140950060 **)(m+0x18) = x; }
    x->sub_140950a60(a);
    U(m,0x10) |= 0x2;
    sub_140930890 *y = *(sub_140930890 **)(m+0x20);
    if (!y) { y = new sub_140930890; *(sub_140930890 **)(m+0x20) = y; }
    U(y,0x10) |= 0x80;
    *(void **)((char *)y+0x48) = v;
    return r;
}
