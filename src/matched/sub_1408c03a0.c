typedef struct { char pad[0x18]; int lo, hi, bits; } A;
extern int sub_140189ca0(void *b, int *out, int bits);
extern int sub_140170f40(int a, int b, int c);
extern void sub_140170df0(int a, int b, int c, const char *s);
extern const char byte_140fd1b10[];

int sub_1408c03a0(A *a, void *b, char *c)
{
    int v;
    int r = sub_140189ca0(b, &v, a->bits);
    if (r)
        return r;
    v += a->lo;
    if (v < a->lo || v > a->hi) {
        if (sub_140170f40(2, 3, 0))
            sub_140170df0(2, 3, 0, byte_140fd1b10);
        return 2;
    }
    *(int *)(c + 0xc) = v;
    return 0;
}
