extern "C" unsigned char sub_14071e310(char *);
extern "C" unsigned char sub_1409af230(char *p) {
    if ((*(int *)(p + 0x10) & 0x5) == 0x5 && sub_14071e310(p + 0x30)) return sub_14071e310(p + 0x58) != 0;
    return 0;
}
