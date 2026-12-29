extern void sub_140c44580(void *, int);
extern void sub_140c42a80(void *, int, int, void *);

void sub_140c4bef0(void *p, void *arg)
{
    sub_140c44580((*(void **)((char *)p + 0x20)), 0);
    sub_140c42a80(p, 0, 0, arg);
}
