int sub_1405244b0(char *);
void sub_140524bc0(char *p) {
    if (!sub_1405244b0(p)) {
        *(int *)(p + 0x50) |= 0x8;
        *(int *)(p + 0x15c) = 1;
        *(int *)(p + 0x90) = 0;
    }
}
