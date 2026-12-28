extern "C" char *g_141872218;
extern "C" void sub_140af9460(int, void *, void *), sub_140af9630(int, void *, void *);
extern "C" void sub_140b04570(void **, void *);

inline bool hasSecond(unsigned flags) { return (flags >> 1) & 1; }
inline bool hasThird(unsigned flags) { return (flags >> 2) & 1; }
extern "C" void sub_140f09da0(char *p, void *out) {
    if (p[0x10] & 1) {
        void *obj = *(void **)(p + 0x18);
        if (!obj) obj = *(void **)(g_141872218 + 0x18);
        sub_140af9460(1, obj, out);
    }
    if (hasSecond(*(unsigned *)(p + 0x10))) {
        void *obj = *(void **)(p + 0x20);
        if (!obj) obj = *(void **)(g_141872218 + 0x20);
        sub_140af9460(2, obj, out);
    }
    if (hasThird(*(unsigned *)(p + 0x10)))
        sub_140af9630(3, *(void **)(p + 0x28), out);
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8))
        sub_140b04570(base, out);
}
