extern "C" void *sub_140188d10(void *, int);
extern "C" int sub_140188a60(char *, void *, void *);
extern "C" int sub_140188140(void *o, char *p, void *unused, void *ctx)
{
    int a = sub_140188a60(p + 0xc, sub_140188d10(o, 0), ctx);
    int b = sub_140188a60(p, sub_140188d10(o, 1), ctx) & a;
    int c = sub_140188a60(p + 4, sub_140188d10(o, 2), ctx) & b;
    int d = sub_140188a60(p + 8, sub_140188d10(o, 3), ctx);
    return d & c & 1;
}
