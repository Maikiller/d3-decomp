extern char *g_14178f840;
unsigned char sub_140798380(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0x7) == 0x7) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_14178f840 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
