extern void *sub_1401f7cd0(char *, void **);
extern void *sub_14010e1b0(char *, void **);
extern void sub_1405df960(void *, void *, void *, void *, void *);
void sub_1405dff70(char *p, void *value)
{
    void *arg = value;
    void *a = sub_1401f7cd0(p + 0x8, &arg);
    void *b = sub_14010e1b0(p + 0x10, &arg);
    void *c = sub_14010e1b0(p + 0xb8, &arg);
    sub_1405df960(*(void **)p, sub_14010e1b0(p + 0xd8, &arg), c, b, a);
}
