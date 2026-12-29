extern void *sub_1401f7cd0(char *, void *);
extern void *sub_14010e1b0(char *, void *);
extern void *sub_1406657f0(void *, void *, void *, void *);
typedef struct { int *c; void **b; } It;
void *sub_140665360(char *x, void *b, int c) {
    It it;
    void *a, *d;
    it.c = &c;
    it.b = &b;
    a = sub_1401f7cd0(x + 0x8, &it);
    d = sub_14010e1b0(x + 0x10, &it);
    return sub_1406657f0(x, sub_14010e1b0(x + 0x50, &it), d, a);
}
