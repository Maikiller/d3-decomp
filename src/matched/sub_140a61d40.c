struct Tag {};
struct Elem { char d[0x20]; };
extern "C" void sub_140175be0(void *);
extern void sub_140a5e970(Elem *, Elem *, Tag);
struct Vec {
    Elem *data;
    __int64 size;
    __int64 cap;
};
struct Holder : Vec {
    ~Holder() {
        sub_140a5e970(data, data + size, Tag());
        if (cap >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
extern "C" void sub_140a61d40(Holder *v) {
    v->~Holder();
}
