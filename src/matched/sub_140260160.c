void *sub_1406deb60(void);
unsigned int sub_140260160(void) {
    void *state = sub_1406deb60();
    if (!state) return 2;
    unsigned int flags = *(int *)((char *)state + 0x10);
    if (flags & 1) {
        if (!(flags & 2)) return 2;
        return 1;
    }
    if (flags & 0x10) return 2;
    return (flags >> 5) & 1;
}
