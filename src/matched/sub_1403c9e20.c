void sub_1403c9f00(void *);
void sub_1403c9a80(int);
void sub_1403c9e20(char *p) {
    sub_1403c9f00(p);
    sub_1403c9a80(*(int *)(p + 0x3c));
    *(int *)(p + 0x3c) = -1;
    *(int *)p = -1;
    *(void **)(p + 0x10) = 0;
}
