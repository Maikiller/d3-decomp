struct Head { char d[0x2d0]; Head &sub_1402a3150(const Head &); };
struct sub_1401ff980 : Head { 
    sub_1401ff980 &operator=(const sub_1401ff980 &o) { sub_1402a3150(o); return *this; }
    ~sub_1401ff980();
};
struct Str {
    void *d[4];
    Str &sub_14017dba0(const Str &);
    Str &operator=(const Str &o) { return sub_14017dba0(o); }
    void sub_14017db80();
    ~Str() { sub_14017db80(); }
};
struct Info : sub_1401ff980 {
    void *x;
    int y;
    Str s;
};
extern "C" int sub_140529e10(void *);
Info sub_140689640(void *, void *);
int sub_140693e20(void *self, void *a, void *b, Info *out) {
    if (sub_140529e10(self)) {
        *out = sub_140689640(a, b);
        return 1;
    }
    return 0;
}
