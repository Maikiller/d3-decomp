struct Tag {};
struct E { char d[0x60]; };
extern "C" void sub_1402fff60(E *, E *, void *, Tag);
extern "C" void sub_140209a90(E *, E *, Tag);
extern "C" void sub_140175be0(void *);
struct V {
    E *data; unsigned __int64 size; __int64 cap;
    ~V() { if (cap >= 0) { sub_140175be0(data); data = 0; } }
    void move(void *to) { Tag t; sub_1402fff60(data, data + size, to, t); }
    void clear() { Tag t; sub_140209a90(data, data + size, t); }
};
extern "C" void sub_1403029b0(V *v, void *to) { v->move(to); v->clear(); v->~V(); }
