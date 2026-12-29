typedef unsigned char u8;
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern "C" char *g_1418091c8;
u8 *sub_14092f2b0(int, const void *, u8 *);
u8 *sub_14084f100(int, const void *, u8 *);
u8 *sub_140af8830(unsigned, u8 *);
u8 *sub_140b046f0(const void *, u8 *);
inline const void *child(const char *m) {
    const void *c = *(void **)(m + 0x18);
    return c ? c : *(void **)(g_1418091c8 + 0x18);
}
inline u8 *varint(unsigned v, u8 *t) {
    if (v < 0x80) { *t = (u8)v; return t + 1; }
    return sub_140af8830(v, t);
}
inline u8 *field(int num, unsigned v, u8 *t) {
    *t++ = (u8)(num << 3);
    return varint(v, t);
}
u8 *sub_14099ae30(char *p, u8 *target) {
    if (hasbit(p, 0))
        target = sub_14092f2b0(1, child(p), target);
    if (hasbit(p, 1))
        target = sub_14084f100(2, *(void **)(p + 0x20), target);
    if (hasbit(p, 2))
        target = field(3, *(unsigned *)(p + 0x28), target);
    char *u = *(char **)(p + 0x8);
    if (u && *(__int64 *)(u + 0x8))
        target = sub_140b046f0(p + 0x8, target);
    return target;
}
