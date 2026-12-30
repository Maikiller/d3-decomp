extern "C" void sub_1404badf0(void *);
struct Temp {
    void *data, *owner, *extra;
    ~Temp() { if (owner) sub_1404badf0(owner); }
};
Temp sub_140a605c0();
extern "C" void sub_140a74450(void *, const Temp &);
struct Dest {
    Dest(const Temp &src) { sub_140a74450(this, src); }
};
inline void *operator new(size_t, void *p) { return p; }
Dest *sub_140a62750(void *p) {
    return new(p) Dest(sub_140a605c0());
}
