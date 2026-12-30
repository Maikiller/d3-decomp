struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_1410b49a0[], g_14108b940[];
extern "C" void sub_140af7270(void *, const void *);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Allocated {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned &mask, unsigned bit) { return (mask & (1u << bit)) != 0; }
struct Str : Allocated {
    char *data;
    u64 len, cap;
    char buf[0x10];
    void sub_14017b950(const char *, u64);
    Str() {
        len = 0;
        data = buf;
        cap = (cap & 0x800000000000000f) | 0xf;
        cap |= 0x8000000000000000;
        data[0] = 0;
    }
};
extern "C" Str *g_14180aec8;
struct Message {
    void *vtable;
    char unknown[8];
    unsigned mask, cached;
    int a, b;
    Str *text;
    int c;
};
extern "C" void sub_1407a1450(Message *self, const Message &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1410b49a0, 0x810e).sub_140ad1360(g_14108b940));
    if (from.mask & 0xff) {
        if (from.mask & 1) {
            const int value = from.a;
            self->mask |= 1;
            self->a = value;
        }
        if (hasbit(from.mask, 1)) {
            const int value = from.b;
            self->mask |= 2;
            self->b = value;
        }
        if (hasbit(from.mask, 2)) {
            const Str &value = *from.text;
            self->mask |= 4;
            Str *dst = self->text;
            if (dst == g_14180aec8) self->text = dst = new Str;
            if (dst != &value) dst->sub_14017b950(value.data, value.len);
        }
        if (hasbit(from.mask, 3)) {
            const int value = from.c;
            self->mask |= 8;
            self->c = value;
        }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
