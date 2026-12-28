extern unsigned char sub_14011d2b0(void *, void *);
extern void sub_14010fb00(void *, void *, int);
int sub_14017c850(char *p, void *src)
{
    if (!sub_14011d2b0(p + 16, src)) return 0;
    sub_14010fb00(p + 16, src, 260);
    return 1;
}
