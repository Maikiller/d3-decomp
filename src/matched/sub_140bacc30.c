extern void sub_140b86020(void *);

void sub_140bacc30(char *p) {
    *(int *)(p + 0x78) = 0;
    *(int *)p = 0;
    sub_140b86020(p + 8);
    *(void **)(p + 0x60) = 0;
    *(void **)(p + 0x68) = 0;
    *(void **)(p + 0x70) = 0;
}
