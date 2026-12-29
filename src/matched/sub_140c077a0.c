unsigned char sub_140b82690(char *);
unsigned char sub_140c077a0(char *p) {
    if (!sub_140b82690(p + 0x8)) {
        return *(int *)(p + 0x3c) != 0;
    }
    return 0;
}
