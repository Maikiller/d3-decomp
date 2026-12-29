void sub_1401fe9f0(void *);
void sub_14087d030(void *);
void *sub_14087cfd0(char *p) {
    sub_1401fe9f0(p);
    *(int *)(p + 0xc) = 0;
    *(void **)(p + 0x90) = 0;
    sub_14087d030(p + 0x98);
    *(unsigned char *)(p + 0x10) = 0;
    return p;
}
