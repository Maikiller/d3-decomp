struct sub_140930890 { char data[0x60]; sub_140930890(); };
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" sub_140930890 *sub_1406076f0(char *p) {
    *(unsigned *)(p + 0x10) |= 2;
    sub_140930890 **slot = (sub_140930890 **)(p + 0x20);
    if (!*slot)
        *slot = new sub_140930890;
    return *slot;
}
