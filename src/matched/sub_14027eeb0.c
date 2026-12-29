struct Tag {};
struct Elem { char d[0x20]; };
extern "C" void sub_140175be0(void *);
extern void sub_14027eb70(Elem *, Elem *, Tag);
struct Vec {
    Elem *data;
    __int64 size;
    __int64 cap;
};
struct Holder : Vec {
    ~Holder() {
        sub_14027eb70(data, data + size, Tag());
        if (cap >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
extern "C" void sub_14027eeb0(Holder *v) {
    v->~Holder();
}
