extern char *g_141801108;
unsigned char sub_1408d9920(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0x7) == 0x7) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_141801108 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
