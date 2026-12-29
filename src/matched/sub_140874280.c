struct Bits {
    unsigned v;
    __forceinline bool b0() const { return (v & 0x1u) != 0; }
    __forceinline bool b1() const { return (v & 0x2u) != 0; }
    __forceinline bool b2() const { return (v & 0x4u) != 0; }
    __forceinline bool b3() const { return (v & 0x8u) != 0; }
};
typedef unsigned char u8;
extern "C" u8 *sub_140752130(int, int, u8 *);
extern "C" u8 *sub_1407521a0(int, int, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
struct Meta {
    char *p;
    __forceinline bool have() const { return p && *(__int64 *)(p + 0x8); }
};
u8 *sub_140874280(char *m, u8 *t)
{
    if (((Bits *)(m + 0x10))->b0())
        t = sub_140752130(0x1, *(int *)(m + 0x18), t);
    if (((Bits *)(m + 0x10))->b1())
        t = sub_1407521a0(0x2, *(int *)(m + 0x1c), t);
    if (((Bits *)(m + 0x10))->b2())
        t = sub_1407521a0(0x3, *(int *)(m + 0x20), t);
    if (((Bits *)(m + 0x10))->b3())
        t = sub_1407521a0(0x4, *(int *)(m + 0x24), t);
    Meta *md = (Meta *)(m + 0x8);
    if (md->have())
        return sub_140b046f0(md, t);
    return t;
}
