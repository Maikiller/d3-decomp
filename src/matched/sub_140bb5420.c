extern void sub_140bb53f0(void *, int, void *);

void *sub_140bb5420(void *p, void *out, int n) {
    struct Pair { __int64 x, y; } zero = {0};
    *(struct Pair *)out = zero;
    sub_140bb53f0(p, n, out);
    return out;
}
