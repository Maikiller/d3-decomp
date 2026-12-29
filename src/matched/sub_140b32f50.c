struct Tag {};
struct Elem { char d[0x50]; };
extern "C" void sub_140175be0(void *);
extern void sub_140b30510(Elem *, Elem *, Tag);
struct Vec {
    Elem *data;
    __int64 size;
    __int64 cap;
};
struct Holder : Vec {
    ~Holder() {
        sub_140b30510(data, data + size, Tag());
        if (cap >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
struct Outer {
    char pad[0x10];
    Holder h;
    ~Outer() {}
};
extern "C" void sub_140b32f50(Outer *p) {
    p->~Outer();
}
