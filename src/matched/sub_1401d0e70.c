extern char *g_1416f5250;
extern void sub_1401756f0(void *, int);

void sub_1401d0e70(void)
{
    void **slot = (void **)(g_1416f5250 + 0xb10);
    sub_1401756f0(*slot, 0);
    *slot = 0;
}
