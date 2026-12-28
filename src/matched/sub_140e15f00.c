struct sub_14092f390 { char data[0x28]; sub_14092f390(); };
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" sub_14092f390 *sub_140e15f00(char *p) {
    *(unsigned *)(p + 0x10) |= 2;
    sub_14092f390 **slot = (sub_14092f390 **)(p + 0x20);
    if (!*slot)
        *slot = new sub_14092f390;
    return *slot;
}
