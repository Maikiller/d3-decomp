void *sub_1401f7cd0(char *, void **);
void *sub_14010e1b0(char *, void **);
void sub_1406099d0(void *, void *, void *, void *, void *, void *);
void sub_140609df0(char *p, void *value)
{
    void *arg = value;
    void *a = sub_1401f7cd0(p + 0x8, &arg);
    void *b = sub_14010e1b0(p + 0x9, &arg);
    void *c = sub_14010e1b0(p + 0xc, &arg);
    void *d = sub_14010e1b0(p + 0x18, &arg);
    sub_1406099d0(*(void **)p, sub_14010e1b0(p + 0x20, &arg), d, c, b, a);
}
