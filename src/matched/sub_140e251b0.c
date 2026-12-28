void *sub_14010e1b0(char *, void **);
void sub_140e250c0(void *, void *, void *, void *, void *, void *, void *);
void sub_140e251b0(char *p) {
    void *tmp;
    sub_140e250c0(*(void **)p,
        sub_14010e1b0(p + 0x88, &tmp),
        sub_14010e1b0(p + 0x60, &tmp),
        sub_14010e1b0(p + 0x38, &tmp),
        sub_14010e1b0(p + 0x30, &tmp),
        sub_14010e1b0(p + 0x10, &tmp),
        sub_14010e1b0(p + 0x8, &tmp));
}
