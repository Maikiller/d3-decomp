extern "C" void *g_141872270;
extern "C" void *sub_140efdae0(int, void *, void *);
extern "C" void *sub_14072d4e0(int, void *, void *);
extern "C" void *sub_140934390(int, void *, void *);
extern "C" void *sub_1407520c0(int, unsigned char, void *);
extern "C" void *sub_140b046f0(void *, void *);

static __inline bool has_bit(const char *bits, int i) { return (((const unsigned *)bits)[i / 32] & (1u << (i % 32))) != 0; }

extern "C" void *sub_140f0a410(void *msg, void *out)
{
    if ((*(int *)((char *)msg + 0x10)) & 1)
        out = sub_140efdae0(1, (*(void * *)((char *)msg + 0x18)) ? (*(void * *)((char *)msg + 0x18)) : (*(void * *)((char *)g_141872270 + 0x18)), out);
    if (has_bit((char *)msg + 0x10, 1))
        out = sub_14072d4e0(2, (*(void * *)((char *)msg + 0x20)), out);
    if (has_bit((char *)msg + 0x10, 2))
        out = sub_140934390(3, (*(void * *)((char *)msg + 0x28)) ? (*(void * *)((char *)msg + 0x28)) : (*(void * *)((char *)g_141872270 + 0x28)), out);
    if (has_bit((char *)msg + 0x10, 3))
        out = sub_1407520c0(4, (*(unsigned char *)((char *)msg + 0x30)), out);
    if ((*(void * *)((char *)msg + 0x8)) && (*(__int64 *)((char *)(*(void * *)((char *)msg + 0x8)) + 0x8)))
        return sub_140b046f0((char *)msg + 8, out);
    return out;
}
