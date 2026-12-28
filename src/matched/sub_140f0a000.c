static __forceinline bool has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}
extern "C" char *g_1418721a0;
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af9030(int, unsigned char, void *);
struct Fields {
    char *data;
    void sub_140b04570(void *);
};

extern "C" void sub_140f0a000(char *p, void *out) {
    if (*(unsigned *)(p + 0x10) & 1) {
        void *value = *(void **)(p + 0x18);
        if (!value)
            value = *(void **)(g_1418721a0 + 0x18);
        sub_140af9460(1, value, out);
    }
    if (has(*(unsigned *)(p + 0x10), 1))
        sub_140af9030(12, *(unsigned char *)(p + 0x20), out);
    Fields *fields = (Fields *)(p + 0x8);
    if (fields->data && *(__int64 *)(fields->data + 0x8))
        fields->sub_140b04570(out);
}
