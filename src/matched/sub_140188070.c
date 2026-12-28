extern "C" void *sub_140188d10(void *, int);
extern "C" int sub_1401889a0(char *, void *, void *);
extern "C" int sub_140188070(void *o, char *p, void *unused, void *ctx)
{
    int a = sub_1401889a0(p + 0xc, sub_140188d10(o, 0), ctx);
    int b = sub_1401889a0(p, sub_140188d10(o, 1), ctx);
    int c = sub_1401889a0(p + 4, sub_140188d10(o, 2), ctx);
    int d = sub_1401889a0(p + 8, sub_140188d10(o, 3), ctx);
    return a ? a : b ? b : c ? c : d;
}
