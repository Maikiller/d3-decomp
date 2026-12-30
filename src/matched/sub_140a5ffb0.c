typedef __int64 i64;
struct Ctrl { void sub_1404badf0(); };
struct Ptr {
    void *p; Ctrl *c;
    Ptr(Ptr &&o) : p(o.p), c(o.c) { o.p = 0; o.c = 0; }
    ~Ptr() { if (c) c->sub_1404badf0(); }
    __forceinline void swap(Ptr &o) { void *tp = p; p = o.p; o.p = tp; Ctrl *tc = c; c = o.c; o.c = tc; }
    __forceinline Ptr &operator=(Ptr &&o) { Ptr((Ptr &&)o).swap(*this); return *this; }
};
struct Less { bool sub_140a931b0(Ptr &, Ptr &); };
extern "C" void sub_140a5ffb0(Ptr *first, i64 hole, i64 top, Ptr &val, Less less) {
    i64 idx = (hole - 1) / 2;
    while (hole > top && less.sub_140a931b0(first[idx], val)) {
        first[hole] = (Ptr &&)first[idx];
        hole = idx;
        idx = (hole - 1) / 2;
    }
    first[hole] = (Ptr &&)val;
}
