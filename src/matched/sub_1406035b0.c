void *sub_1401f7cd0(char *, void **);
void *sub_14010e1b0(char *, void **);
void sub_1406033e0(void *, void *, void *, void *, void *, void *, void *);
extern "C" void sub_1406035b0(char *p, void *value)
{
    void *arg = value;
    void *a = sub_1401f7cd0(p + 0x8, &arg);
    void *b = sub_14010e1b0(p + 0x10, &arg);
    void *c = sub_14010e1b0(p + 0x28, &arg);
    void *d = sub_14010e1b0(p + 0x30, &arg);
    void *e = sub_14010e1b0(p + 0x38, &arg);
    sub_1406033e0(*(void **)p, sub_14010e1b0(p + 0x40, &arg), e, d, c, b, a);
}
