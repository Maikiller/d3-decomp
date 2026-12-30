struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_141128d00[], g_14108b940[];
extern "C" void sub_140af7270(void *, const void *);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Allocated {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
};
struct Str {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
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
struct Nested { void sub_14093d510(const Nested &); };
struct Message {
    void *vtable;
    char unknown[8];
    unsigned mask, cached;
    union { Nested *nested; int number; Str *text; };
    int kind;
    void sub_14094cca0();
    Nested *sub_14094d470();
};
extern "C" const Nested *sub_14094cff0();
extern "C" void sub_14093f400(Message *self, const Message &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_141128d00, 0x36bc).sub_140ad1360(g_14108b940));
    switch (from.kind) {
    case 1:
        {
            Nested *target = self->sub_14094d470();
            const Nested *source = from.kind == 1 ? from.nested : sub_14094cff0();
            target->sub_14093d510(*source);
        }
        break;
    case 2: {
        int value = from.number;
        if (self->kind != 2) {
            self->sub_14094cca0();
            self->kind = 2;
        }
        self->number = value;
        break;
    }
    case 3: {
        const Str &value = *from.text;
        if (self->kind != 3) {
            self->sub_14094cca0();
            self->kind = 3;
            self->text = new Str;
        }
        Str *dst = self->text;
        if (dst != &value) dst->sub_14017b950(value.data, value.len);
        break;
    }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
