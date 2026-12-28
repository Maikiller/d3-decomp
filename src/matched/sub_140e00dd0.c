void *sub_14010e1b0(char *, void **);
void sub_140df9030(void *, void *, void *, void *, void *, void *, void *);
void sub_140e00dd0(char *p) {
    void *tmp;
    sub_140df9030(*(void **)p,
        sub_14010e1b0(p + 0xb0, &tmp),
        sub_14010e1b0(p + 0x88, &tmp),
        sub_14010e1b0(p + 0x58, &tmp),
        sub_14010e1b0(p + 0x30, &tmp),
        sub_14010e1b0(p + 0x28, &tmp),
        sub_14010e1b0(p + 0x8, &tmp));
}
