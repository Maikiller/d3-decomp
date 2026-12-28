extern "C" void *sub_140188d10(void *, int);
extern "C" void sub_140188b00(char *, void *, void *);
extern "C" void sub_1401882f0(void *o, char *p, void *unused, void *ctx)
{
    sub_140188b00(p + 0xc, sub_140188d10(o, 0), ctx);
    sub_140188b00(p, sub_140188d10(o, 1), ctx);
    sub_140188b00(p + 4, sub_140188d10(o, 2), ctx);
    sub_140188b00(p + 8, sub_140188d10(o, 3), ctx);
}
