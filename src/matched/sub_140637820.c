struct Tag {};
void sub_140298cb0(void *, void *, Tag);
void sub_140175be0(void *);
struct A { char d[0x38]; };
struct V {
    char p[0x10]; A *data; __int64 count, cap;
    __forceinline ~V() {
        sub_140298cb0(data, data + count, Tag());
        if (cap >= 0) { sub_140175be0(data); data = 0; }
    }
};
struct sub_140637820 { V v; ~sub_140637820(); };
sub_140637820::~sub_140637820() {}
