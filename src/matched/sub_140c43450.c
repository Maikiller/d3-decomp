extern int sub_140c43820(void *, int, int, void *, void *);

int sub_140c43450(void *p, void *unused, void *a, void *b)
{
    if (b && !(*(char *)((char *)p + 0x1cd)))
        return sub_140c43820(p, 1, 0, a, b);
    return 0;
}
