typedef unsigned __int64 u64;
extern "C" unsigned char *sub_14072d4e0(int, void *, unsigned char *);
extern "C" unsigned char *sub_14072d460(int, void *, unsigned char *);
extern "C" unsigned char *sub_140af8830(unsigned, unsigned char *);
extern "C" unsigned char *sub_140b046f0(void *, unsigned char *);
struct Unknown { void *a; u64 size; };
struct Msg {
    char pad[8]; Unknown *unknown;
    unsigned bits;
    bool has1() const { return (bits & 1) != 0; }
    bool has2() const { return (bits & 2) != 0; }
    bool has3() const { return (bits & 4) != 0; }
    bool has4() const { return (bits & 8) != 0; }
};
extern "C" unsigned char *sub_1407bf4a0(Msg *m, unsigned char *t)
{
    if (m->has1()) t = sub_14072d4e0(1, *(void **)((char *)m + 0x18), t);
    if (m->has2()) t = sub_14072d4e0(2, *(void **)((char *)m + 0x20), t);
    if (m->has3()) t = sub_14072d460(3, *(void **)((char *)m + 0x28), t);
    if (m->has4()) {
        unsigned v = *(unsigned *)((char *)m + 0x30);
        *t++ = 0x20;
        if (v < 0x80) *t++ = (unsigned char)v;
        else t = sub_140af8830(v, t);
    }
    void **u = (void **)((char *)m + 0x8);
    if (*u && ((Unknown *)*u)->size)
        return sub_140b046f0(u, t);
    return t;
}
