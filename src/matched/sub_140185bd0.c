extern "C" void *g_1413e03b8;
extern "C" void *g_14146e280;
extern "C" void *sub_140188d10(void *, int);
extern "C" int sub_140188a60(char *, void *, void *);
extern "C" int sub_140188c20(char *, void *, void *);
extern "C" int sub_140185bd0(void *o, char *p, void *unused, void *ctx)
{
    if (g_14146e280 == g_1413e03b8) {
        int a = sub_140188a60(p, sub_140188d10(o, 0), ctx);
        int b = sub_140188a60(p + 4, sub_140188d10(o, 1), ctx);
        return a & b & 1;
    } else {
        int a = sub_140188c20(p, sub_140188d10(o, 0), ctx);
        int b = sub_140188c20(p + 4, sub_140188d10(o, 1), ctx);
        return a & b & 1;
    }
}
