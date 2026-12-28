extern char *g_1416f5250;
extern void sub_1401d1100(void);

void sub_1401d1040(void)
{
    char *p = *(char **)(g_1416f5250 + 0xb10);
    *(int *)(p + 0x13d4) = 0;
    sub_1401d1100();
    *(int *)(p + 0x13dc) = 1;
}
