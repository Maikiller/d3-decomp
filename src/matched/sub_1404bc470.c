extern char *g_1416c60d0;
extern int sub_1406ee4e0(void);
void sub_1404bc470(void)
{
    char *p = g_1416c60d0;
    if (*(int *)(p + 0x1b88) == 1) {
        *(int *)(p + 0x1b88) = 2;
        *(int *)(p + 0x1b94) = sub_1406ee4e0() + 0x78;
    }
}
