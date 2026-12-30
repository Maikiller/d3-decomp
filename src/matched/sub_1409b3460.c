struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct Finisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_141139e10[], g_14108b940[];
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
void sub_1409b3460(char * p, char * src) {
    !(src != p) ? Finisher().sub_140ad1230(sub_140ad10f0(3, g_141139e10, 0x1a8).sub_140ad1360(g_14108b940)) : (void)0;
    if (*(unsigned *)(src + 0x10) & 0xff) {
        if (has(*(unsigned *)(src + 0x10), 0)) {
            int value = *(int *)(src + 0x18);
            *(unsigned *)(p + 0x10) |= 1;
            *(int *)(p + 0x18) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 1)) {
            int value = *(int *)(src + 0x1c);
            *(unsigned *)(p + 0x10) |= 2;
            *(int *)(p + 0x1c) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 2)) {
            int value = *(int *)(src + 0x28);
            *(unsigned *)(p + 0x10) |= 4;
            *(int *)(p + 0x28) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 3)) {
            String &value = **(String **)(src + 0x20);
            *(unsigned *)(p + 0x10) |= 8;
            String *s = *(String **)(p + 0x20);
            if (s == g_14180aec8) {
                s = new String;
                *(String **)(p + 0x20) = s;
            }
            if (s != &value) s->sub_14017b950(value.data, value.length);
        }
    }
    sub_140af7270(p + 0x8, src + 0x8);
}
