struct Args { void *a; };
extern "C" {
void *sub_14010e1b0(void *, Args *);
void *sub_1401f7cd0(void *, Args *);
void sub_140dfc0d0(void *, void *, void *, void *, void *, void *);
}
extern "C" void sub_140e006d0(char *p, void *x) {
    Args args;
    args.a = x;
    void *a = sub_14010e1b0(p + 0x8, &args);
    void *b = sub_14010e1b0(p + 0x28, &args);
    void *c = sub_14010e1b0(p + 0x58, &args);
    void *d = sub_1401f7cd0(p + 0x88, &args);
    sub_140dfc0d0(*(void **)p, sub_14010e1b0(p + 0x90, &args), d, c, b, a);
}
