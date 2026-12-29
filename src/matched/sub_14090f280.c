extern __declspec(noalias) void *sub_14010e1b0(char *, void **);
extern __declspec(noalias) void *sub_1401f7cd0(char *, void **);
extern void sub_1405df940(void *, void *, void *, void *);
void sub_14090f280(char *p, void *cursor) {
    void *tmp = cursor;
    void *a = sub_14010e1b0(p + 0x8, &tmp);
    void *b = sub_1401f7cd0(p + 0xc, &tmp);
    sub_1405df940(*(void **)p, sub_14010e1b0(p + 0x10, &tmp), b, a);
}
