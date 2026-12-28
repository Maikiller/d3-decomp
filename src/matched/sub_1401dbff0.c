extern char *g_1416f5250;
extern void sub_1401da4b0(void *);
extern void sub_1407421d0(void *);
extern void sub_1401c35d0(void);

void sub_1401dbff0(char *p)
{
    sub_1401da4b0(*(char **)(g_1416f5250 + 0xb30) + 40);
    if (p) sub_1407421d0(p + 0xd988);
    sub_1401c35d0();
}
