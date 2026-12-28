extern "C" void *g_1413e03b8;
extern "C" void *g_14146e280;
extern "C" void *sub_140188d10(void *, int);
extern "C" int sub_1401889a0(char *, void *, void *);
extern "C" int sub_140188b80(char *, void *, void *);
extern "C" int sub_140185c80(void *o, char *p, void *unused, void *ctx)
{
    if (g_14146e280 == g_1413e03b8) {
        int a = sub_1401889a0(p, sub_140188d10(o, 0), ctx);
        int b = sub_1401889a0(p + 4, sub_140188d10(o, 1), ctx);
        return a ? a : b;
    } else {
        int a = sub_140188b80(p, sub_140188d10(o, 0), ctx);
        int b = sub_140188b80(p + 4, sub_140188d10(o, 1), ctx);
        return a ? a : b;
    }
}
