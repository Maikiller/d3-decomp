extern __declspec(noalias) void *sub_14010e1b0(char *, void **);
extern void *sub_140552340(void *, void *, void *, void *);
void *sub_140e1bf10(char *p) {
    void *tmp;
    void *a = sub_14010e1b0(p + 0x8, &tmp);
    void *b = sub_14010e1b0(p + 0x28, &tmp);
    return sub_140552340(*(void **)p, sub_14010e1b0(p + 0x30, &tmp), b, a);
}
