extern char *g_141808a58;
unsigned char sub_14096b660(char *p) {
    unsigned flags = *(unsigned *)(p + 0x10);
    if ((flags & 0x9) == 0x9) {
        if (flags & 1) {
            void **obj = *(void ***)(p + 0x18);
            if (!obj)
                obj = *(void ***)(g_141808a58 + 0x18);
            return (*(unsigned char (***)(void **))obj)[4](obj) != 0;
        }
        return 1;
    }
    return 0;
}
