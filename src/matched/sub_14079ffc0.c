struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct Finisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1410b49a0[], g_14108b940[];
extern "C" void *sub_140175460(size_t);
struct String {
    char * data;
    size_t length, capacity;
    char buffer[0x10];
    String() {
        length = 0;
        data = buffer;
        capacity = (capacity & 0x800000000000000f) | 0xf;
        capacity |= 0x8000000000000000;
        data[0] = 0;
    }
    void sub_14017b950(char *, size_t);
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern String *g_14180aec8;
extern "C" void sub_140af7270(char *, char *);
inline bool has(unsigned bits, int i) {
    return (bits & (1u << (i % 32))) != 0;
}
void sub_14079ffc0(char * p, char * src) {
    !(src != p) ? Finisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x6a25).sub_140ad1360(g_14108b940)) : (void)0;
    if (*(unsigned *)(src + 0x10) & 0xff) {
        if (has(*(unsigned *)(src + 0x10), 0)) {
            __int64 value = *(__int64 *)(src + 0x18);
            *(unsigned *)(p + 0x10) |= 1;
            *(__int64 *)(p + 0x18) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 1)) {
            __int64 value = *(__int64 *)(src + 0x20);
            *(unsigned *)(p + 0x10) |= 2;
            *(__int64 *)(p + 0x20) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 2)) {
            String &value = **(String **)(src + 0x28);
            *(unsigned *)(p + 0x10) |= 4;
            String *s = *(String **)(p + 0x28);
            if (s == g_14180aec8) {
                s = new String;
                *(String **)(p + 0x28) = s;
            }
            if (s != &value) s->sub_14017b950(value.data, value.length);
        }
    }
    sub_140af7270(p + 0x8, src + 0x8);
}
