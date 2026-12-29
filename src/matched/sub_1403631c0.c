extern void *sub_140197fd0(void *);
extern char *sub_1401981a0(void *);
extern void sub_1401ba4e0(void *, void *, void *);
void *sub_1403631c0(void *p)
{
    char *a = sub_1401981a0(sub_140197fd0(p));
    sub_1401ba4e0(p, *(void **)a, a + 8);
    return p;
}
