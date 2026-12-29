extern void sub_140832e10(void *);
extern void *sub_1406dde20(void *);
extern void sub_140120500(int, void *);

void sub_1406def10(void *p)
{
    sub_140832e10(p);
    if (sub_1406dde20(p))
        sub_140120500(3, (char *)p + 0x10);
}
