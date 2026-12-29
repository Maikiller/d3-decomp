struct Bits {
    unsigned v;
    __forceinline bool b0() const { return (v & 0x1u) != 0; }
    __forceinline bool b1() const { return (v & 0x2u) != 0; }
    __forceinline bool b2() const { return (v & 0x4u) != 0; }
    __forceinline bool b3() const { return (v & 0x8u) != 0; }
};
extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140af9710(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
struct Meta {
    char *p;
    __forceinline bool have() const { return p && *(__int64 *)(p + 0x8); }
};
void sub_1408b0c00(char *m, void *t)
{
    if (((Bits *)(m + 0x10))->b0())
        sub_140af92b0(0x1, *(int *)(m + 0x18), t);
    if (((Bits *)(m + 0x10))->b1())
        sub_140af92b0(0x2, *(int *)(m + 0x1c), t);
    if (((Bits *)(m + 0x10))->b2())
        sub_140af9710(0x3, *(int *)(m + 0x20), t);
    Meta *md = (Meta *)(m + 0x8);
    if (md->have())
        sub_140b04570(md, t);
}
