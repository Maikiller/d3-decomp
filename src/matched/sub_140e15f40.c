struct sub_14092f3e0 { char data[0x28]; sub_14092f3e0(); };
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" sub_14092f3e0 *sub_140e15f40(char *p) {
    *(unsigned *)(p + 0x10) |= 1;
    sub_14092f3e0 **slot = (sub_14092f3e0 **)(p + 0x18);
    if (!*slot)
        *slot = new sub_14092f3e0;
    return *slot;
}
