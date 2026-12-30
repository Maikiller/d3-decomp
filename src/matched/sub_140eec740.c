typedef unsigned char u8;
extern "C" char *g_141871df8;
extern "C" u8 *sub_14092f2b0(int, void *, u8 *);
extern "C" u8 *sub_140af8830(unsigned, u8 *);
extern "C" u8 *sub_140ee42a0(int, void *, u8 *);
extern "C" u8 *sub_140ee44a0(int, void *, u8 *);
extern "C" u8 *sub_140ee4220(int, void *, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
inline bool has(char *p, unsigned bit) {
    return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0;
}
inline u8 *varint(unsigned v, u8 *t) {
    if (v < 0x80) { *t = (u8)v; return t + 1; }
    return sub_140af8830(v, t);
}
inline u8 *uint32field(unsigned v, u8 *t) {
    *t = 0x18; t++;
    return varint(v, t);
}
#define MSG(o) (*(void **)(p + o) ? *(void **)(p + o) : *(void **)(g_141871df8 + o))
u8 *sub_140eec740(char *p, u8 *t) {
    if (has(p, 0))
        t = sub_14092f2b0(1, MSG(0x18), t);
    if (has(p, 1))
        t = sub_14092f2b0(2, MSG(0x20), t);
    if (has(p, 2))
        t = uint32field(*(unsigned *)(p + 0x40), t);
    if (has(p, 3))
        t = sub_140ee42a0(4, MSG(0x28), t);
    if (has(p, 4))
        t = sub_140ee44a0(5, MSG(0x30), t);
    if (has(p, 5))
        t = sub_140ee4220(0x64, MSG(0x38), t);
    char *unknown = *(char **)(p + 0x8);
    if (unknown && *(__int64 *)(unknown + 0x8))
        return sub_140b046f0(p + 0x8, t);
    return t;
}
