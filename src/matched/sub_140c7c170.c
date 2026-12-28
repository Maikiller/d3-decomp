extern void sub_140c9ea50(void *);
int sub_140c7c170(char *p) {
    void *a = *(void **)(p + 0x11490);
    if (a) sub_140c9ea50(a);
    void *b = *(void **)(p + 0x114a0);
    if (b) sub_140c9ea50(b);
    return 0;
}
