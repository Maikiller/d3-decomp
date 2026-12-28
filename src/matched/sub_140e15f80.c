struct sub_14095b520 { char data[0x58]; sub_14095b520(); };
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" sub_14095b520 *sub_140e15f80(char *p) {
    *(unsigned *)(p + 0x10) |= 2;
    sub_14095b520 **slot = (sub_14095b520 **)(p + 0x20);
    if (!*slot)
        *slot = new sub_14095b520;
    return *slot;
}
