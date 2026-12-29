int sub_14073c620(void *);
int sub_14076f2f0(int, int);
int sub_140738590(char *p) {
    if (sub_14073c620(p) == 0x38) return 1;
    return sub_14076f2f0(0x40504, *(int *)(p + 0x90));
}
