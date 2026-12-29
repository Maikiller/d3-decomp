struct Bits {
    unsigned v;
    __forceinline bool b0() const { return (v & 0x1u) != 0; }
    __forceinline bool b1() const { return (v & 0x2u) != 0; }
    __forceinline bool b2() const { return (v & 0x4u) != 0; }
    __forceinline bool b3() const { return (v & 0x8u) != 0; }
};
typedef unsigned char u8;
extern "C" u8 *sub_14072d460(int, __int64, u8 *);
extern "C" u8 *sub_1407520c0(int, bool, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
struct Meta {
    char *p;
    __forceinline bool have() const { return p && *(__int64 *)(p + 0x8); }
};
struct Msg {
    char *d;
    __forceinline bool has0() const { return (*(unsigned *)(d + 0x10) & 0x1u) != 0; }
    __forceinline bool has1() const { return (*(unsigned *)(d + 0x10) & 0x2u) != 0; }
};
u8 *sub_140a7c720(char *m, u8 *t)
{
    Msg *x = (Msg *)&m;
    if (((Bits *)(m + 0x10))->b0())
        t = sub_14072d460(0x1, *(__int64 *)(m + 0x18), t);
    if (((Bits *)(m + 0x10))->b1())
        t = sub_1407520c0(0x2, *(bool *)(m + 0x20), t);
    Meta *md = (Meta *)(m + 0x8);
    if (md->have())
        return sub_140b046f0(md, t);
    return t;
}
