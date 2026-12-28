extern char *g_141809600;
unsigned char sub_1409af1e0(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0xf) == 0xf) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_141809600 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
