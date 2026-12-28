void *sub_14010e1b0(char *, void **);
void sub_140df9030(void *, void *, void *, void *, void *, void *, void *);
void sub_140dfa0d0(char *p) {
    void *tmp;
    sub_140df9030(*(void **)p,
        sub_14010e1b0(p + 0xb0, &tmp),
        sub_14010e1b0(p + 0x90, &tmp),
        sub_14010e1b0(p + 0x68, &tmp),
        sub_14010e1b0(p + 0x40, &tmp),
        sub_14010e1b0(p + 0x28, &tmp),
        sub_14010e1b0(p + 0x8, &tmp));
}
