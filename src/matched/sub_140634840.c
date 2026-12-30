void sub_140520690(void *, int, void *, int);
void sub_140634840(char *p, void *ctx, int x, void *a, void *b, void *c) {
    void (*fn)(int, void *, void *, void *) = *(void (**)(int, void *, void *, void *))p;
    if (fn) fn(x, a, b, p + 0x10);
    else if (x) sub_140520690(ctx, x, c, 0);
}
