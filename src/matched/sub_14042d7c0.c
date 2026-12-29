extern void sub_1401ba4e0(void *, void *, void *);
extern void *sub_1401ba3b0(void);

void *sub_14042d7c0(void *p, void *src)
{
    sub_1401ba4e0(p, *(void **)src, (char *)src + 8);
    void *other = sub_1401ba3b0();
    sub_1401ba4e0((char *)p + 0x208, *(void **)other, (char *)other + 8);
    return p;
}
