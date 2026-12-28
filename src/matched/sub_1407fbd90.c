extern char *g_1417a3800;
unsigned char sub_1407fbd90(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0x7) == 0x7) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_1417a3800 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
