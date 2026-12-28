extern void *sub_1401f7cd0(void *, void **);
extern void *sub_14010e1b0(void *, void **);
extern void sub_14020a8b0(void *, void *, void *);

void sub_14020a900(char *p, void *a, void *b)
{
    void *key[2];
    key[1] = a;
    key[0] = b;
    void *right = sub_1401f7cd0(p + 8, key);
    void *left = sub_14010e1b0(p + 16, key);
    sub_14020a8b0(p, left, right);
}
