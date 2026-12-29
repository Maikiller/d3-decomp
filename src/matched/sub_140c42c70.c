int sub_140c42f40(void *, char *, int, int, int, void *);

int sub_140c42c70(char *p, unsigned char flag) {
    return sub_140c42f40(*(void **)(p + 0x20), p, 0, 6, flag, 0);
}
