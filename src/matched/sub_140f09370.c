extern "C" char *g_141872268;
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af93d0(int, void *, void *);
extern "C" void sub_140af9030(int, unsigned char, void *);
struct Fields {
    char *data;
    void sub_140b04570(void *);
};
static __forceinline bool has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}

extern "C" void sub_140f09370(char *p, void *out) {
    if (*(unsigned *)(p + 0x10) & 1) {
        void *value = *(void **)(p + 0x18);
        if (!value)
            value = *(void **)(g_141872268 + 0x18);
        sub_140af9460(1, value, out);
    }
    if (has(*(unsigned *)(p + 0x10), 1))
        sub_140af93d0(2, *(void **)(p + 0x20), out);
    if (has(*(unsigned *)(p + 0x10), 2)) {
        void *value = *(void **)(p + 0x28);
        if (!value)
            value = *(void **)(g_141872268 + 0x28);
        sub_140af9460(3, value, out);
    }
    if (has(*(unsigned *)(p + 0x10), 3))
        sub_140af9030(4, *(unsigned char *)(p + 0x30), out);
    Fields *fields = (Fields *)(p + 0x8);
    if (fields->data && *(__int64 *)(fields->data + 0x8))
        fields->sub_140b04570(out);
}
