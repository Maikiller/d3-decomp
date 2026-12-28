struct Tag {};
void sub_14029fe20(void *, void *, Tag);
void sub_140175be0(void *);
struct A { char d[0xa8]; };
struct V {
    char p[0x8]; A *data; __int64 count, cap;
    __forceinline ~V() {
        sub_14029fe20(data, data + count, Tag());
        if (cap >= 0) { sub_140175be0(data); data = 0; }
    }
};
struct sub_1406acb40 { V v; ~sub_1406acb40(); };
sub_1406acb40::~sub_1406acb40() {}
