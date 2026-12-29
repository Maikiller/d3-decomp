void sub_1401756f0(void *, int);

void sub_14057fb30(char *p) {
    *(int *)p = 0;
    sub_1401756f0(*(void **)(p + 0x20), 0);
    *(void **)(p + 0x20) = 0;
    *(int *)(p + 0x2c) = 0;
}
