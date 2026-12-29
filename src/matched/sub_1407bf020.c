typedef unsigned char u8;
extern "C" u8 *sub_140af8830(unsigned, u8 *);
extern "C" u8 *sub_14072d4e0(int, void *, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
struct Unk { void **p; };
__forceinline bool has_b(char *self) { return (*(unsigned *)(self + 0x10) & 0x2u) != 0; }
extern "C" u8 *sub_1407bf020(char *self, u8 *target)
{
    if (*(u8 *)(self + 0x10) & 0x1) {
        unsigned v = *(unsigned *)(self + 0x20);
        *target++ = 0x8;
        if (v < 0x80)
            *target++ = (u8)v;
        else
            target = sub_140af8830(v, target);
    }
    if (has_b(self))
        target = sub_14072d4e0(0x2, *(void **)(self + 0x18), target);
    char *u = *(char **)(self + 0x8);
    if (u && *(void **)(u + 0x8))
        return sub_140b046f0(self + 0x8, target);
    return target;
}
