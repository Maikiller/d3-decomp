extern "C" unsigned char sub_14071e310(char *);
extern "C" unsigned char sub_140845f20(char *p) {
    if ((*(int *)(p + 0x10) & 0xcf) == 0xcf && sub_14071e310(p + 0x28)) return sub_14071e310(p + 0x40) != 0;
    return 0;
}
