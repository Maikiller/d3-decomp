typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" void sub_140c74374(void *, const void *, u64);
struct Str;
extern "C" void sub_140176e10(Str *, u64);
struct Str {
    char *ptr; u64 size;
    u64 cap : 63; u64 own : 1;
    char buf[16];
    Str(const char *s, u64 n) : size(0) {
        ptr = buf; cap = 15; own = 1; buf[0] = 0;
        sub_140176e10(this, n);
        if (n) sub_140c74374(ptr, s, n);
        ptr[n] = 0;
        size = n;
    }
    ~Str() { if (!own) sub_140175be0(ptr); }
};
struct Stream;
extern "C" void sub_140538260(Stream *, int, int);
extern "C" void sub_140538410(Stream *);
struct Out {};
extern "C" Out &sub_1402f5130(Out &, const void *);
extern "C" Out &sub_14049f230(Out &, const void *);
struct Stream {
    char head[0x10];
    Out out;
    char pad0[0x27];
    char *pbase, *pptr;
    char pad1[8];
    char *data;
    u64 size;
    char pad2[0x40];
    Stream(int mode) { sub_140538260(this, mode, 1); }
    ~Stream() { sub_140538410(this); }
    const Str get() { u64 n = pptr - pbase; u64 &sz = size; if (n > sz) { data[n] = 0; sz = n; } return Str(data, sz); }
    Str str() { Str r = get(); return r; }
};
extern "C" void sub_140a7e530(void *, int, const Str &);
extern "C" void sub_140a96a00(void *self, const void *a, const void *b, const void *c) {
    Stream s(0x18);
    sub_14049f230(sub_1402f5130(sub_14049f230(s.out, a), b), c);
    sub_140a7e530(self, 1, s.str());
}
