extern void *vt_140fd2430[];
extern void sub_14017db80(void *p);
extern void sub_140c71878(void *p, int sz, int n, void (*d)(void *));
extern void sub_140175470(void *p, int n);

void *sub_1402685f0(char *a, unsigned int flags)
{
    sub_14017db80(a + 0xa08);
    *(void **)a = vt_140fd2430;
    sub_140c71878(a + 0x478, 0x18, 2, sub_14017db80);
    if (flags & 1)
        sub_140175470(a, 0xa38);
    return a;
}
