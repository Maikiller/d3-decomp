void *sub_14010e1b0(char *, void **);
void sub_140df9030(void *, void *, void *, void *, void *, void *, void *);
void sub_140e00c70(char *p) {
    void *tmp;
    sub_140df9030(*(void **)p,
        sub_14010e1b0(p + 0xd0, &tmp),
        sub_14010e1b0(p + 0xa8, &tmp),
        sub_14010e1b0(p + 0x78, &tmp),
        sub_14010e1b0(p + 0x50, &tmp),
        sub_14010e1b0(p + 0x28, &tmp),
        sub_14010e1b0(p + 0x8, &tmp));
}
