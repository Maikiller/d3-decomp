extern void sub_140c9ead0(void *);
int sub_140c7c1b0(char *p) {
    void *a = *(void **)(p + 0x114a0);
    if (a) sub_140c9ead0(a);
    void *b = *(void **)(p + 0x11490);
    if (b) sub_140c9ead0(b);
    return 0;
}
