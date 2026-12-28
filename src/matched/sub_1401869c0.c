extern void *g_1413e03b8, *g_14146e2b0;
void *sub_140188d10(void *, int);
int sub_1401889a0(int *, void *, void *);
int sub_140188b80(int *, void *, void *);
int sub_1401869c0(void *a, int *out, void *unused, void *ctx)
{
    int r1, r2, r3, r4;
    if (g_14146e2b0 == g_1413e03b8) {
        r1 = sub_1401889a0(out, sub_140188d10(a, 0), ctx);
        r2 = sub_1401889a0(out + 1, sub_140188d10(a, 1), ctx);
        r3 = sub_1401889a0(out + 2, sub_140188d10(a, 2), ctx);
        r4 = sub_1401889a0(out + 3, sub_140188d10(a, 3), ctx);
    } else {
        r1 = sub_140188b80(out, sub_140188d10(a, 0), ctx);
        r2 = sub_140188b80(out + 1, sub_140188d10(a, 1), ctx);
        r3 = sub_140188b80(out + 2, sub_140188d10(a, 2), ctx);
        r4 = sub_140188b80(out + 3, sub_140188d10(a, 3), ctx);
    }
    if (r1) return r1;
    if (r2) return r2;
    if (r3) return r3;
    return r4;
}
