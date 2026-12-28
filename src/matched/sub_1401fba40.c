extern char *g_1416f5250;
extern void sub_140173530(void *);
extern void sub_1401756f0(void *, int);

void sub_1401fba40(void)
{
    char *p = *(char **)(g_1416f5250 + 0xb08);
    void **slot = (void **)(p + 0xe58);
    sub_140173530(*slot);
    sub_1401756f0(*slot, 0);
    *slot = 0;
}
