extern "C" void *sub_140b79000(void *, void *);
extern "C" void sub_140b77ce0(void *);
struct R {
    char *p; void *q;
    __forceinline R(char *a, void *t) : p(a), q(t) { if (p) sub_140b77ce0(p + 8); }
    R(const R &); R(R &&); ~R();
};
struct C {
    __forceinline R get() { R r((char *)this, sub_140b79000((char *)this + 0x38, this)); return r; }
    R sub_140b772d0();
};
R C::sub_140b772d0() { return get(); }
