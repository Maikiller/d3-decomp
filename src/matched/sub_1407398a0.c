int sub_14073a970(void *);
char *sub_14073a0c0(void *);

int sub_1407398a0(void *self) {
    if (!sub_14073a970(self))
        return -1;
    char *p = sub_14073a0c0(self);
    return *(int *)(p + 0x50);
}
