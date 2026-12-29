extern "C" char *g_1417a3800;
extern "C" unsigned char *sub_1407f73a0(int, const void *, unsigned char *);
extern "C" unsigned char *sub_140af8830(unsigned, unsigned char *);
extern "C" unsigned char *sub_140b046f0(void *, unsigned char *);
__forceinline bool has(const char *p, unsigned mask) { return (*(const unsigned *)(p + 0x10) & mask) != 0; }
struct Unknown {
    char *p;
    bool empty() const { return !p || !*(__int64 *)(p + 8); }
};
__forceinline unsigned char *Varint(unsigned value, unsigned char *target)
{
    if (value < 0x80) {
        *target = (unsigned char)value;
        return target + 1;
    }
    return sub_140af8830(value, target);
}

extern "C" unsigned char *sub_140806140(char *self, unsigned char *target)
{
    if (has(self, 0x1)) {
        void *m = *(void **)(self + 0x18);
        target = sub_1407f73a0(0x1, m ? m : *(void **)(g_1417a3800 + 0x18), target);
    }
    if (has(self, 0x2)) {
        unsigned v = *(unsigned *)(self + 0x20);
        *target++ = 0x10;
        target = Varint(v, target);
    }
    if (has(self, 0x4)) {
        unsigned v = *(unsigned *)(self + 0x24);
        *target++ = 0x18;
        target = Varint(v, target);
    }
    Unknown *u = (Unknown *)(self + 0x8);
    if (!u->empty())
        return sub_140b046f0(u, target);
    return target;
}
