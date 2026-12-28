extern char *g_14178f688;
unsigned char sub_140797e10(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0x3) == 0x3) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_14178f688 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
