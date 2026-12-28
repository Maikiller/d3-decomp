extern "C" void *g_1413e03b8;
extern "C" void *g_14146e2a0;
extern "C" void *sub_140188d10(void *, int);
extern "C" void sub_140188b00(char *, void *, void *);
extern "C" void sub_140188ca0(char *, void *, void *);
extern "C" void sub_140186580(void *o, char *p, void *unused, void *ctx)
{
    if (g_14146e2a0 == g_1413e03b8) {
        sub_140188b00(p, sub_140188d10(o, 0), ctx);
        sub_140188b00(p + 4, sub_140188d10(o, 1), ctx);
        sub_140188b00(p + 8, sub_140188d10(o, 2), ctx);
    } else {
        sub_140188ca0(p, sub_140188d10(o, 0), ctx);
        sub_140188ca0(p + 4, sub_140188d10(o, 1), ctx);
        sub_140188ca0(p + 8, sub_140188d10(o, 2), ctx);
    }
}
