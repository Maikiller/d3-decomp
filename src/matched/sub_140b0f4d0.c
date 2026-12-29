struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1411683e0[];
extern "C" void sub_140af7270(char *, char *);
extern "C" void *sub_140175460(size_t);
struct String {
    char *data;
    size_t length, capacity;
    char buf[0x10];
    String() {
        length = 0;
        data = buf;
        capacity = (capacity & 0x800000000000000f) | 0xf;
        capacity |= 0x8000000000000000;
        data[0] = 0;
    }
    void sub_14017b950(char *, size_t);
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern String *g_14180aec8;
inline bool has(unsigned bits, int i) {
    return (bits & (1u << (i % 32))) != 0;
}
void sub_140b0f4d0(char *p, char *src) {
    !(src != p) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1411683e0, 0x1eef).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
    if (*(unsigned *)(src + 0x10) & 0xff) {
        if (*(unsigned *)(src + 0x10) & 1) {
            String &value = **(String **)(src + 0x18);
            *(unsigned *)(p + 0x10) |= 1;
            String *s = *(String **)(p + 0x18);
            if (s == g_14180aec8) {
                s = new String;
                *(String **)(p + 0x18) = s;
            }
            if (s != &value) s->sub_14017b950(value.data, value.length);
        }
        if (has(*(unsigned *)(src + 0x10), 1)) {
            unsigned char value = *(unsigned char *)(src + 0x20);
            *(unsigned *)(p + 0x10) |= 2;
            *(unsigned char *)(p + 0x20) = value;
        }
    }
    sub_140af7270(p + 0x8, src + 0x8);
}
